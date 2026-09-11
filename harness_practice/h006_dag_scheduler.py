"""
Harness 刷题 #6 —— 依赖任务调度器（DAG + 并发上限 + 失败重试 / 超时）

背景：Harness 的并行 Agent / 子任务编排本质是个调度问题：任务有依赖、有并发
上限、可能 fail 要重试、可能 timeout。用"确定性"的失败模型来模拟，比随机模拟
更能测出正确性。

题目描述：
实现 schedule(tasks, max_concurrent)，按"轮"（round）确定性调度：
- 每轮选出所有 ready 任务（依赖均已成功、自身尚未成功、未永久失败），
  按 id 升序取前 max_concurrent 个，同轮并行执行。
- 一轮时长 = 该轮所有任务 duration 的最大值（并行节省时间）。
- 失败模型（确定性）：
  * fail_times > 0：前 fail_times 次运行都会失败（也消耗一轮时长），
    之后重试成功——模拟 flaky 任务。
  * 设置了 timeout 且 duration > timeout：该次即永久失败（FAILED），
    依赖它的任务将永远无法就绪，最终标记 blocked。
- 输出：
  {
    "rounds":   [{"ids": [...], "failures": set(), "len": n}, ...],  # 执行顺序
    "states":   {id: "success" | "failed (retry)" | "FAILED (timeout)" | "blocked" | "pending"},
    "makespan": 总耗时（各轮时长之和）
  }

任务字段：
    {"id": "a", "duration": 2, "deps": [], "fail_times": 0, "timeout": None}

示例：
    tasks = [
        {"id": "a", "duration": 1, "deps": []},
        {"id": "b", "duration": 2, "deps": ["a"]},
        {"id": "c", "duration": 3, "deps": ["a"]},
        {"id": "d", "duration": 1, "deps": ["b", "c"]},
    ]
    schedule(tasks, 2)
    # rounds: [a] → [b,c] → [d]；makespan = 1 + 3 + 1 = 5

考察：拓扑就绪判断、贪心并发、失败重试语义、无进度终止（依赖失败 / 环路）
"""


def schedule(tasks, max_concurrent):
    remaining_fail = {t["id"]: t.get("fail_times", 0) for t in tasks}
    duration = {t["id"]: t.get("duration", 1) for t in tasks}
    done = set()              # 成功完成
    failed = set()            # 永久失败（超时）
    states = {t["id"]: "pending" for t in tasks}
    rounds = []
    makespan = 0

    while True:
        ready = []
        for t in sorted(tasks, key=lambda x: x["id"]):
            if t["id"] in done or t["id"] in failed:
                continue
            if all(d in done for d in t.get("deps", [])):
                ready.append(t)

        if not ready:
            break

        selected = ready[:max_concurrent]
        round_len = max(duration[t["id"]] for t in selected)
        failures = set()
        for t in selected:
            tid = t["id"]
            if remaining_fail[tid] > 0:
                remaining_fail[tid] -= 1
                states[tid] = "failed (retry)"
                failures.add(tid)
            elif t.get("timeout") is not None and duration[tid] > t["timeout"]:
                failed.add(tid)
                states[tid] = "FAILED (timeout)"
                failures.add(tid)
            else:
                done.add(tid)
                states[tid] = "success"

        makespan += round_len
        rounds.append({"ids": [t["id"] for t in selected], "failures": failures, "len": round_len})

    for t in tasks:
        if t["id"] not in done and t["id"] not in failed:
            states[t["id"]] = "blocked"
    return {"rounds": rounds, "states": states, "makespan": makespan}


def test():
    # 1) 串行依赖：即使 k=2 也无法并行
    tasks = [
        {"id": "a", "duration": 1, "deps": []},
        {"id": "b", "duration": 2, "deps": ["a"]},
        {"id": "c", "duration": 3, "deps": ["b"]},
    ]
    r = schedule(tasks, 2)
    assert [x["ids"] for x in r["rounds"]] == [["a"], ["b"], ["c"]]
    assert r["makespan"] == 6
    print("✓ 串行依赖：无法并行")

    # 2) 无依赖并行与并发上限
    indep = [
        {"id": "a", "duration": 1, "deps": []},
        {"id": "b", "duration": 1, "deps": []},
    ]
    r = schedule(indep, 2)
    assert [x["ids"] for x in r["rounds"]] == [["a", "b"]] and r["makespan"] == 1
    r = schedule(indep, 1)
    assert [x["ids"] for x in r["rounds"]] == [["a"], ["b"]] and r["makespan"] == 2
    print("✓ 并行与并发上限")

    # 3) 混合 DAG + 并发上限
    tasks = [
        {"id": "a", "duration": 1, "deps": []},
        {"id": "b", "duration": 2, "deps": ["a"]},
        {"id": "c", "duration": 3, "deps": ["a"]},
        {"id": "d", "duration": 1, "deps": ["b", "c"]},
    ]
    r = schedule(tasks, 2)
    assert [x["ids"] for x in r["rounds"]] == [["a"], ["b", "c"], ["d"]]
    assert r["makespan"] == 1 + 3 + 1
    print("✓ 混合 DAG")

    # 4) flaky：先失败一次再重试成功
    r = schedule([{"id": "t", "duration": 1, "deps": [], "fail_times": 1}], 1)
    assert len(r["rounds"]) == 2 and r["states"]["t"] == "success"
    assert r["rounds"][0]["failures"] == {"t"}
    assert r["rounds"][1]["failures"] == set()
    assert r["makespan"] == 2     # 失败那次也消耗时长
    print("✓ 失败重试")

    # 5) 超时永久失败 → 依赖被阻塞
    tasks = [
        {"id": "a", "duration": 5, "deps": [], "timeout": 2},
        {"id": "b", "duration": 1, "deps": ["a"]},
    ]
    r = schedule(tasks, 2)
    assert r["states"]["a"] == "FAILED (timeout)"
    assert r["states"]["b"] == "blocked"
    print("✓ 超时失败 + 依赖阻塞")

    # 6) 并发上限截断 + id 升序确定性
    tasks = [
        {"id": "p", "duration": 1, "deps": []},
        {"id": "q", "duration": 2, "deps": []},
        {"id": "s", "duration": 1, "deps": []},
    ]
    r = schedule(tasks, 2)
    assert [x["ids"] for x in r["rounds"]] == [["p", "q"], ["s"]]
    assert r["makespan"] == 2 + 1
    print("✓ 并发上限截断 + 确定性顺序")

    print("\n全部用例通过！")


if __name__ == "__main__":
    test()
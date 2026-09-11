"""
Harness 刷题 #5 —— 上下文窗口压缩（Token 预算分配 / 消息裁剪）

背景：Agent 多轮对话里上下文会自动膨胀，超过 token 上限就要裁剪。行业里常见的
策略是：system prompt 永远保留，其次是**最近的**消息，旧消息整条丢弃（或合并成
一条摘要）。这道题模拟的就是压缩策略。

题目描述：
实现 compress_context(system, messages, budget, token_fn=None, summarize_fn=None)。

- system:  str              # 系统提示，永远保留，不可裁剪
- messages: list[dict]      # [{"role": "user"/"assistant", "content": str}, ...]
- budget:  int              # 上下文总 token 预算（含 system）
- token_fn: (str)->int      # token 计数函数；默认按字符数 len() 近似
- summarize_fn: (list[dict])->str  # 可选：把被丢弃的消息合成摘要
返回：
    {
      "kept":    [...],     # 保留的消息（保持原顺序）
      "summary": str,       # 摘要说明（默认"已裁剪 N 条…节省 M tokens"）
      "dropped": [...],     # 被整条丢弃的消息
    }

策略（确定性）：
1. system + 全部消息放得下 → 原样返回，summary 为空。
2. 放不下 → 从**最旧**的开始裁剪，优先保留**最新**的消息：
   - 从最后一条往前，能整条放下就整条保留；
   - 第一次遇到"单独这条都放不下"的消息：截断它的前缀到能放下为止
     （只截这一条，保证至少留一点最新信息），它之前更旧的整条丢弃；
   - 连一个字符都放不下 → 这条也丢弃。
3. system 超预算时：system 仍保留，消息全部丢弃（宁可超标记为 available 也
   不丢 system），summary 里会体现。
4. 有 summarize_fn 时用它对 dropped 生成摘要，否则用默认文案。

示例（token_fn = len，预算按字符）：
    messages = [user: "A"*10, assistant: "B"*10, user: "C"*10]
    compress_context("SYSTEM", msgs, 26)
    # system=6t + m3=10t + m2=10t = 26，刚好放下最新两条
    # dropped=[m1], kept=[m2, m3]

考察：token 计数模拟、优先级取舍（system > 最新 > 旧）、截断回调、确定性
"""


def _fit_prefix(content, full_len, cap, token_fn):
    """在 content 里找最长前缀，使其 token 数 <= cap。假定 token_fn 单调。"""
    if token_fn is len:
        return min(cap, full_len)
    lo, hi = 0, full_len
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if token_fn(content[:mid]) <= cap:
            lo = mid
        else:
            hi = mid - 1
    return lo


def compress_context(system, messages, budget, token_fn=None, summarize_fn=None):
    if token_fn is None:
        token_fn = len
    sys_len = token_fn(system)

    if not messages:
        return {"kept": [], "summary": "", "dropped": []}

    lens = [token_fn(m["content"]) for m in messages]
    if sys_len + sum(lens) <= budget:
        return {"kept": list(messages), "summary": "", "dropped": []}

    msg_budget = budget - sys_len      # 可能为负（system 已超预算）
    kept = []                          # 先按"新 -> 旧"累积，末尾再反转
    dropped = []
    truncated_info = None              # (index, 被截掉的部分token数)

    i = len(messages) - 1
    while i >= 0:
        L = lens[i]
        if msg_budget <= 0:
            dropped = messages[:i + 1]
            break
        if L <= msg_budget:
            kept.append(messages[i])
            msg_budget -= L
            i -= 1
            continue
        # 这一条放不下：截断其前缀，更旧的整条丢弃
        n = _fit_prefix(messages[i]["content"], L, msg_budget, token_fn)
        if n > 0:
            partial = dict(messages[i])
            partial["content"] = messages[i]["content"][:n]
            kept.append(partial)
            truncated_info = (i, L - n)
            dropped = messages[:i]
        else:
            dropped = messages[:i + 1]
        break

    kept.reverse()

    saved = sum(token_fn(m["content"]) for m in dropped)
    count = len(dropped)
    if truncated_info:
        saved += truncated_info[1]
        count += 1

    if dropped or truncated_info:
        if summarize_fn:
            summary = summarize_fn(dropped)
        else:
            summary = f"[已裁剪/截断 {count} 条较旧消息，节省约 {saved} tokens]"
    else:
        summary = ""

    return {"kept": kept, "summary": summary, "dropped": dropped}


def test():
    def short_messages():
        return [
            {"role": "user", "content": "A" * 10},
            {"role": "assistant", "content": "B" * 10},
            {"role": "user", "content": "C" * 10},
        ]

    # 1) 空间充足 → 原样保留
    r = compress_context("SYSTEM", short_messages(), 100)
    assert r["kept"] == short_messages() and r["summary"] == "" and r["dropped"] == []
    print("✓ 空间充足：全部保留")

    # 2) 预算不足：保最新，丢最旧
    msgs = short_messages()                       # 6 + 30 = 36
    r = compress_context("SYSTEM", msgs, 26)      # 只够 system + 最新两条
    assert [m["content"][:1] for m in r["kept"]] == ["B", "C"]
    assert r["dropped"] == [{"role": "user", "content": "A" * 10}]
    assert r["summary"] == "[已裁剪/截断 1 条较旧消息，节省约 10 tokens]"
    print("✓ 预算不足：从最旧开始丢")

    # 3) 只有一条且太大 → 截断前缀
    r = compress_context("SYSTEM", [{"role": "user", "content": "A" * 10}], 6 + 4)
    assert r["kept"][0]["content"] == "A" * 4
    assert r["summary"] == "[已裁剪/截断 1 条较旧消息，节省约 6 tokens]"
    print("✓ 单条超预算：截断前缀")

    # 4) system 超预算 → system 保留，消息全丢
    r = compress_context("X" * 50, [{"role": "user", "content": "A" * 10}], 40)
    assert r["kept"] == [] and r["dropped"] == [{"role": "user", "content": "A" * 10}]
    print("✓ system 超预算：消息全丢")

    # 5) 自定义摘要回填
    r = compress_context("SYSTEM", short_messages(), 26,
                         summarize_fn=lambda dl: f"定制:踢了{len(dl)}条")
    assert r["summary"] == "定制:踢了1条"
    print("✓ 自定义 summarizer")

    print("\n全部用例通过！")


if __name__ == "__main__":
    test()
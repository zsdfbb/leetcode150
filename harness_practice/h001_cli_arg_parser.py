"""
Harness 刷题 #1 —— 命令行参数解析器（CLI Argument Parser）

背景：Harness 的 Agent 工具调用需要把模型输出/原始命令行解析成严格的结构化参数，
"从一个 token 流按规则提取结构"就是典型的参数解析状态机。

题目描述：
实现 parse_args(argv, schema)，把命令行参数解析成结构化结果，返回：
{
  "flags":       set[str],      # 出现的布尔 flag（以 schema 中的 name 命名）
  "options":     dict[str,str], # 带值选项 name -> 值
  "positionals": list[str],     # 位置参数
  "errors":      list[str],     # 解析错误（尽量继续解析，不中断）
}
schema 里的每个选项：
    {"name": "output", "short": "o", "long": "output", "takes_value": True}

支持规则：
1. 短选项 -v；可连写 -abc（等价于 -a -b -c）
2. 带值短选项三种写法：-ovalue / -o=value / -o value
3. 长选项 --output；带值写法：--output value / --output=value
4. 单独 "--" 之后的 token 全部当作 positionals
5. 单独的 "-" 视为 positional（通常代表标准输入/stdin）
6. 未知选项、缺值、flag 却给了值 → 记入 errors（不中断其它解析）
7. 连写中遇到带值选项，该选项"吃掉"cluster 剩余字符（-von → -v 且 -o 值为 "n"）

示例：
    schema = [
        {"name": "verbose",  "short": "v", "long": "verbose",   "takes_value": False},
        {"name": "output",   "short": "o", "long": "output",    "takes_value": True},
        {"name": "max-lines","short": "n", "long": "max-lines", "takes_value": True},
        {"name": "all",      "short": "a", "long": "all",       "takes_value": False},
    ]
    parse_args(["-v", "-o", "out.txt", "input.txt"])
    # flags={"verbose"}, options={"output":"out.txt"}, positionals=["input.txt"], errors=[]

考察：状态机（逐段扫描）、边界 case（连写 / 缺值 / "--" / 未知选项 / "-"）、
      三通道输出造型（flags / options / positionals）
"""


def parse_args(argv, schema):
    short_of = {opt["short"]: opt for opt in schema if opt.get("short")}
    long_of = {opt["long"]: opt for opt in schema if opt.get("long")}

    flags, options, positionals, errors = set(), {}, [], []

    i = 0
    while i < len(argv):
        tok = argv[i]

        if tok == "--":
            positionals.extend(argv[i + 1:])
            break
        if tok == "-" or not tok.startswith("-"):
            positionals.append(tok)
            i += 1
            continue

        if tok.startswith("--"):
            name, sep, inline = tok[2:].partition("=")
            opt = long_of.get(name)
            if opt is None:
                errors.append(f"unknown option --{name}")
                i += 1
                continue
            key = opt["name"]
            if opt["takes_value"]:
                if sep:
                    value = inline
                elif i + 1 < len(argv):
                    i += 1
                    value = argv[i]
                else:
                    errors.append(f"option --{name} requires a value")
                    i += 1
                    continue
                options[key] = value
            else:
                if sep:
                    errors.append(f"option --{name} does not take a value")
                else:
                    flags.add(key)
            i += 1
            continue

        # 短选项 cluster：-abc
        j = 1
        while j < len(tok):
            c = tok[j]
            opt = short_of.get(c)
            if opt is None:
                errors.append(f"unknown option -{c}")
                j += 1
                continue
            key = opt["name"]
            if not opt["takes_value"]:
                flags.add(key)
                j += 1
                continue

            # 带值选项：吃剩余字符（-ovalue / -o=value），或取下一个 token（-o value）
            rest = tok[j + 1:]
            if rest.startswith("="):
                options[key] = rest[1:]
            elif rest:
                options[key] = rest
            else:
                if i + 1 < len(argv):
                    i += 1
                    options[key] = argv[i]
                else:
                    errors.append(f"option -{c} requires a value")
            j = len(tok)   # cluster 结束

        i += 1

    return {"flags": flags, "options": options, "positionals": positionals, "errors": errors}


def test():
    schema = [
        {"name": "verbose",  "short": "v", "long": "verbose",   "takes_value": False},
        {"name": "output",   "short": "o", "long": "output",    "takes_value": True},
        {"name": "max-lines","short": "n", "long": "max-lines", "takes_value": True},
        {"name": "all",      "short": "a", "long": "all",       "takes_value": False},
    ]

    # 1) 基础
    r = parse_args(["-v", "-o", "out.txt", "input.txt"], schema)
    assert r["flags"] == {"verbose"}
    assert r["options"] == {"output": "out.txt"}
    assert r["positionals"] == ["input.txt"] and r["errors"] == []
    print("✓ 基础: -v -o out.txt => verbose + output")

    # 2) 连写：cluster 内带值选项取下一个 token / 吃剩余字符
    r = parse_args(["-vo", "out.txt", "in.txt"], schema)
    assert r["flags"] == {"verbose"} and r["options"] == {"output": "out.txt"}
    assert r["positionals"] == ["in.txt"] and r["errors"] == []
    r = parse_args(["-von", "in.txt"], schema)
    assert r["flags"] == {"verbose"} and r["options"] == {"output": "n"}
    assert r["positionals"] == ["in.txt"] and r["errors"] == []
    print("✓ 连写: -vo value / -von(-o 吃 'n')")

    # 3) -- 分隔符
    r = parse_args(["-v", "-o=out.txt", "--", "-v", "-n"], schema)
    assert r["flags"] == {"verbose"} and r["options"] == {"output": "out.txt"}
    assert r["positionals"] == ["-v", "-n"] and r["errors"] == []
    print("✓ '--' 之后全部视为位置参数")

    # 4) 长选项两种取值写法
    r = parse_args(["--output", "x", "--max-lines=5"], schema)
    assert r["options"] == {"output": "x", "max-lines": "5"} and r["errors"] == []
    print("✓ 长选项: --output x 与 --max-lines=5")

    # 5) flag 却给了值
    r = parse_args(["--output=x", "--verbose=y"], schema)
    assert r["errors"] == ["option --verbose does not take a value"]
    assert r["options"] == {"output": "x"} and "verbose" not in r["flags"]
    print("✓ flag 给值 -> 报错")

    # 6) 缺值 / 未知选项
    r = parse_args(["-o"], schema)
    assert r["errors"] == ["option -o requires a value"]
    r = parse_args(["--unknown"], schema)
    assert r["errors"] == ["unknown option --unknown"]
    r = parse_args(["-x", "file"], schema)
    assert r["errors"] == ["unknown option -x"] and r["positionals"] == ["file"]
    print("✓ 缺值 / 未知选项 -> 报错")

    # 7) cluster 内未知短选项：记错误但继续
    r = parse_args(["-ab"], schema)
    assert r["flags"] == {"all"} and r["errors"] == ["unknown option -b"]
    print("✓ cluster 内未知短选项 -> 记录错误并继续")

    # 8) 单独的 "-"
    r = parse_args(["-"], schema)
    assert r["positionals"] == ["-"] and r["errors"] == []
    print("✓ 单独的 '-' 视为位置参数")

    print("\n全部用例通过！")


if __name__ == "__main__":
    test()
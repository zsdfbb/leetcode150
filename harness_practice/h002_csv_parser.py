"""
Harness 刷题 #2 —— CSV 解析器（状态机）

背景：Harness 需要把工具输出 / 数据导出喂给模型。CSV 这类"带引号与转义的结构化
文本"必须按规格精确解析，是工程笔试高频状态机题。

题目描述：
实现 parse_csv(text)，按 RFC 4180 风格解析 CSV，返回 list[list[str]]（每行一个
字段列表）。格式错误抛 ValueError。

规则：
1. 逗号分隔字段
2. 字段可用双引号包裹；引号内的逗号 / 换行是字段内容的一部分
3. 引号内的 "" 表示一个转义的双引号字符
4. 引号结束之后只允许出现 逗号 / 换行 / 文件结尾，否则报错（如 "a"b）
5. 引号只能出现在字段开头；字段已有内容再出现引号 → 报错（如 a"b）
6. 未闭合的引号 → 报错
7. 忽略 CR（兼容 CRLF）；空行跳过；首尾空格保留原样（不 trim）
8. 文件末尾无换行也正常结束（"a,b" → [["a","b"]]）

示例：
    parse_csv('"a,b",c')                  # [['a,b', 'c']]
    parse_csv('"he said ""hi"" here"')    # ['he said "hi" here']
    parse_csv('"line1\nline2"')           # [["line1\nline2"]]
    parse_csv('a"b')                # ValueError

考察：状态机（in_field / in_quoted）、转义、多行字段、错误边界
"""


def parse_csv(text):
    rows, row, field = [], [], []
    in_quotes = False
    line_active = False   # 当前行是否出现过内容/引号（用于跳过空行）
    i, n = 0, len(text)

    while i < n:
        ch = text[i]

        if in_quotes:
            if ch == '"':
                if i + 1 < n and text[i + 1] == '"':      # 转义引号 ""
                    field.append('"')
                    i += 2
                    continue
                in_quotes = False
                i += 1
                if i < n and text[i] not in (",", "\n", "\r"):
                    raise ValueError(f"unexpected char {text[i]!r} after closing quote at {i}")
                continue
            field.append(ch)
            line_active = True
            i += 1
            continue

        if ch == '"':
            if field:
                raise ValueError(f"quote inside unquoted field at {i}")
            in_quotes = True
            line_active = True
            i += 1
            continue

        if ch == ",":
            row.append("".join(field))
            field = []
            line_active = True   # 出现逗号即说明这是一条有结构的数据行
            i += 1
            continue

        if ch == "\n":
            row.append("".join(field))
            field = []
            if line_active:
                rows.append(row)
            row = []
            line_active = False
            i += 1
            continue

        if ch == "\r":
            i += 1
            continue

        field.append(ch)
        line_active = True
        i += 1

    if in_quotes:
        raise ValueError("unclosed quoted field")
    row.append("".join(field))
    if line_active:
        rows.append(row)
    return rows


def test():
    # 基础
    assert parse_csv("a,b,c") == [["a", "b", "c"]]
    assert parse_csv("a,b,c\n") == [["a", "b", "c"]]
    assert parse_csv(" a ,  b ") == [[" a ", "  b "]]   # 空格保留
    assert parse_csv("a,") == [["a", ""]]
    assert parse_csv(",") == [["", ""]]
    print("✓ 基础字段")

    # 引号 / 转义 / 多行
    assert parse_csv('"a,b",c') == [["a,b", "c"]]
    assert parse_csv('"he said ""hi""",x') == [['he said "hi"', "x"]]
    assert parse_csv('"line1\nline2",c') == [["line1\nline2", "c"]]
    assert parse_csv('""') == [[""]]
    print("✓ 引号 / 转义 / 多行字段")

    # 空输入与空行
    assert parse_csv("") == []
    assert parse_csv("\n\n") == []
    print("✓ 空输入 / 空行")

    # 错误边界
    for bad in ['"unclosed', '"a"b']:
        try:
            parse_csv(bad)
            raise AssertionError(f"应抛 ValueError: {bad!r}")
        except ValueError:
            pass
    try:
        parse_csv('a"b')
        raise AssertionError("应抛 ValueError: a\"b")
    except ValueError:
        pass
    print("✓ 错误边界（未闭合引号 / 引号后乱字符 / 字段中间引号）")

    print("\n全部用例通过！")


if __name__ == "__main__":
    test()
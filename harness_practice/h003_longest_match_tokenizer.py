"""
Harness 刷题 #3 —— 最长匹配切分 / 敏感词替换（BPE 贪心分词 + Trie）

背景：Harness 要把模型输入切分成 token、或对工具输出做敏感词过滤，两件事本质
相同：给定一个"词表"，从左向右贪心地匹配**最长**词。这正是 BPE 分词的贪心版，
也是你示例里第 2 题的变体。

题目描述：
实现两个函数：
1. tokenize(text, vocab) -> list[str]
   从左向右做最长匹配：在当前位置，选择 vocab 中能匹配的最长前缀词；未匹配的
   单字符原样输出为一个 token。
2. mask_text(text, pattern_map) -> str
   把命中的模式替换成 replacement（贪心最长匹配，单遍扫描，不重新检查替换结果）。
   pattern_map: {敏感词: 替换文本}

规则 / 边界：
- 最长优先：vocab {"他","他们","他们村"} + "他们村" → ["他们村"]（不是 "他" 起头）
- 从左到右，匹配后前进匹配长度，不回头、不重新扫描替换结果
- 单个 char 未命中 → 原样输出
- 用 Trie 优化前缀查找，避免每个位置都遍历整个词表

示例：
    vocab = {"他们": 2, "他们村": 3, "电话": 5}
    tokenize("他们村的电话")           # ['他们村', '的', '电话']
    mask_text("他们村的电话", {"他们村": "<A>", "电话": "<B>"})   # '<A>的<B>'

考察：贪心策略（最长优先）、Trie 前缀树、单遍扫描 / 不重扫、重叠模式边界
"""


class TrieNode:
    __slots__ = ("children", "is_end", "payload")

    def __init__(self):
        self.children = {}
        self.is_end = False
        self.payload = None


def _build_trie(entries):
    root = TrieNode()
    for word, payload in entries.items():
        if not word:
            continue
        node = root
        for ch in word:
            node = node.children.setdefault(ch, TrieNode())
        node.is_end = True
        node.payload = payload
    return root


def _longest_match(text, root):
    """在 text 开头找最长命中；返回 (命中长度, payload)，无命中 (0, None)。"""
    node, matched_len, payload, j = root, 0, None, 0
    while j < len(text):
        node = node.children.get(text[j])
        if node is None:
            break
        j += 1
        if node.is_end:
            matched_len, payload = j, node.payload
    return matched_len, payload


def tokenize(text, vocab):
    root = _build_trie(vocab)
    out, i = [], 0
    while i < len(text):
        ln, _ = _longest_match(text[i:], root)
        if ln:
            out.append(text[i:i + ln])
            i += ln
        else:
            out.append(text[i])
            i += 1
    return out


def mask_text(text, pattern_map):
    root = _build_trie(pattern_map)
    out, i = [], 0
    while i < len(text):
        ln, payload = _longest_match(text[i:], root)
        if ln:
            out.append(payload)
            i += ln
        else:
            out.append(text[i])
            i += 1
    return "".join(out)


def test():
    vocab = {"他们": 2, "他们村": 3, "电话": 5}

    # 最长优先 + 前进不回退
    assert tokenize("他们村的电话", vocab) == ["他们村", "的", "电话"]
    assert tokenize("aaa", {"a": 1, "aa": 2}) == ["aa", "a"]      # 最长优先
    assert tokenize("abc", {"ab": 1, "bc": 2}) == ["ab", "c"]     # 从左到右，不看后面
    assert tokenize("ab", {"ab": 1, "abc": 2}) == ["ab"]          # 词表更长但不适用
    assert tokenize("", vocab) == []
    print("✓ 最长匹配 tokenize")

    # 敏感词替换
    assert mask_text("他们村的电话", {"他们村": "<A>", "电话": "<B>"}) == "<A>的<B>"
    assert mask_text("aa", {"a": "X"}) == "XX"
    assert mask_text("abab", {"aba": "X"}) == "Xb"                # 单遍、不重叠
    assert mask_text("", {"a": "X"}) == ""
    print("✓ 敏感词替换（不重扫）")

    print("\n全部用例通过！")


if __name__ == "__main__":
    test()
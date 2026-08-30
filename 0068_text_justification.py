"""
LeetCode 68. 文本左右对齐 (Text Justification)

题目描述：
给定一个单词数组 words 和一个长度 maxWidth ，重新排版单词，使其成为每行恰好有 maxWidth 个字符，
且左右两端对齐的文本。
你应该使用"贪心算法"放置单词：也就是说，尽可能多地往每行中放置单词。必要时可用空格 ' ' 填充，
使得每行恰好有 maxWidth 个字符。
要求：
1. 一行中的单词之间应使用单个空格分隔。
2. 最后一行：单词之间只用单个空格分隔，不插入额外空格。
3. 倒数第二行及之前的行：单词之间应均匀分配空格。如果某行单词间的空格不能均匀分配，
   则左侧放置的空格数要多于右侧的空格数。

示例：
输入：words = ["This", "is", "an", "example", "of", "text", "justification."], maxWidth = 16
输出：
[
   "This    is    an",
   "example  of text",
   "justification.  "
]
"""

from typing import List


class Solution:
    def fullJustify(self, words: List[str], maxWidth: int) -> List[str]:
        res = []
        i, n = 0, len(words)

        while i < n:
            # 第 1 步：确定本行能放下的单词数 [i, j)
            line_len = len(words[i])
            j = i + 1
            while j < n and line_len + 1 + len(words[j]) <= maxWidth:
                line_len += 1 + len(words[j])
                j += 1

            # 本行的单词是 words[i:j]
            num_words = j - i
            num_spaces = maxWidth - sum(len(w) for w in words[i:j])

            if j == n or num_words == 1:
                # 情况 A：最后一行，或本行只有一个单词 → 左对齐
                line = ' '.join(words[i:j])
                line += ' ' * (maxWidth - len(line))
            else:
                # 情况 B：均匀分配空格（左侧偏多）
                slots = num_words - 1          # 单词间的空位数
                base = num_spaces // slots     # 平均每段空格数
                extra = num_spaces % slots     # 左侧多出的"多 1 空格"段数

                line_parts = []
                for k in range(slots):
                    line_parts.append(words[i + k])
                    line_parts.append(' ' * (base + (1 if k < extra else 0)))
                line_parts.append(words[j - 1])
                line = ''.join(line_parts)

            res.append(line)
            i = j

        return res


def test():
    s = Solution()
    out = s.fullJustify(
        ["This", "is", "an", "example", "of", "text", "justification."], 16
    )
    expected = [
        "This    is    an",
        "example  of text",
        "justification.  ",
    ]
    assert out == expected, f"\nGot:      {out}\nExpected: {expected}"
    print("✓ 测试1通过: 典型用例")

    out2 = s.fullJustify(["What", "must", "be", "shall", "be."], 12)
    expected2 = ["What must be", "shall be.   "]
    assert out2 == expected2, f"\nGot:      {out2}\nExpected: {expected2}"
    print("✓ 测试2通过: 含最后一行场景")

    out3 = s.fullJustify(
        ["Science", "is", "what", "we", "understand"], 20
    )
    expected3 = ["Science  is  what we", "understand          "]
    assert out3 == expected3, f"\nGot:      {out3}\nExpected: {expected3}"
    print("✓ 测试3通过: 末行末尾补空格 + 普通行均匀分配")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
逐行贪心装单词。每一行先决定能装下哪些单词，然后分两种情况拼接：
（1）最后一行或本行只有 1 个单词 → 左对齐，末尾补空格；
（2）普通行 → 把总空格数均匀分到 (n-1) 个间隔，左侧间隔多 1 个空格（如果有余数）。

图示：

    words = ["This", "is", "an", "example", ...], maxWidth = 16

    ┌─────────────────────────────────────────┐
    │  行 1: ["This","is","an"]              │
    │    字母长度 3+2+2 = 7                   │
    │    需补空格 = 16-7 = 9                   │
    │    间隔数 = 2                            │
    │    平均 = 9//2 = 4, 余数 = 1            │
    │    分配: 4+1=5 空格 + 4 空格             │
    │    → "This" + " "*5 + "is" + " "*4 + "an"│
    │    → "This    is    an"                 │
    │                                         │
    │  行 3 (最后一行): ["justification."]    │
    │    左对齐 → "justification." + " "*2   │
    └─────────────────────────────────────────┘

    空格分配细节（普通行）：
    ┌─────────────────────────────────────────┐
    │  num_spaces = 9, slots = 2             │
    │  base = 4, extra = 1                   │
    │  间隔 0: 4 + (1 if 0<1 else 0) = 5    │
    │  间隔 1: 4 + (1 if 1<1 else 0) = 4    │
    └─────────────────────────────────────────┘

时间复杂度：O(n × L)，n 为单词数，L 为 maxWidth（每行拼接 O(L)）。
空间复杂度：O(L)，res 与单行字符串的长度均不超过 maxWidth 的常数倍。
"""

if __name__ == "__main__":
    test()

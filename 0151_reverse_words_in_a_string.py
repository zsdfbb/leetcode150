"""
LeetCode 151. 翻转字符串里的单词 (Reverse Words in a String)

题目描述：
给你一个字符串 s ，请你反转字符串中单词的顺序。
单词是由非空格字符组成的字符串。s 中至少存在一个单词。
你可以假设字符串中单词之间用单个空格分隔，且字符串首尾不含空格。
反转后的字符串中单词之间用单个空格分隔，且字符串首尾不含空格。

示例：
输入：s = "the sky is blue"
输出："blue is sky the"

输入：s = "  hello world  "
输出："world hello"
"""

class Solution:
    def reverseWords(self, s: str) -> str:
        # Python 内置 split 默认按任意连续空白分隔，并自动去掉首尾空格
        words = s.split()
        words.reverse()
        return ' '.join(words)


def test():
    s = Solution()
    assert s.reverseWords("the sky is blue") == "blue is sky the"
    print("✓ 测试1通过: the sky is blue -> blue is sky the")
    assert s.reverseWords("  hello world  ") == "world hello"
    print("✓ 测试2通过: 首尾多余空格被剥除")
    assert s.reverseWords("a good   example") == "example good a"
    print("✓ 测试3通过: 中间多空格自动折叠")
    assert s.reverseWords("single") == "single"
    print("✓ 测试4通过: 单单词边界")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
用 split 把字符串按空白切成单词列表，reverse 反转，' '.join 重新拼接。
Python 的 str.split() 默认按任意连续空白拆分并去掉首尾空格，
完美契合本题"单词间只保留一个空格、首尾无空格"的要求。

图示：

    s = "  the sky   is blue  "

    ┌─────────────────────────────────────────┐
    │  s.split()       → ['the','sky','is','blue'] │
    │  .reverse()      → ['blue','is','sky','the'] │
    │  ' '.join(...)   → "blue is sky the"     │
    └─────────────────────────────────────────┘

    若想避免依赖 split，可手写：倒序扫描，单词入栈，再逆序拼接。
    这里直接走 split 是最简洁且符合 LeetCode 期望输出的写法。

时间复杂度：O(n)
空间复杂度：O(n)，n 为字符串长度（中间存储单词数组与结果串）。
"""

if __name__ == "__main__":
    test()

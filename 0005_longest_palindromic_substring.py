"""
LeetCode 5. 最长回文子串 (Longest Palindromic Substring)

题目描述：
给你一个字符串 s，找到 s 中最长的回文子串。

示例：
输入：s = "babad"
输出："bab"
"""


class Solution:
    def longestPalindrome(self, s: str) -> str:
        def expand(left, right):
            while left >= 0 and right < len(s) and s[left] == s[right]:
                left -= 1
                right += 1
            return s[left + 1:right]

        result = ""
        for i in range(len(s)):
            odd = expand(i, i)
            even = expand(i, i + 1)
            result = max(result, odd, even, key=len)

        return result


def test():
    s = Solution()
    assert s.longestPalindrome("babad") in ["bab", "aba"]
    print("✓ 测试1通过")
    assert s.longestPalindrome("cbbd") == "bb"
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
中心扩展法。从每个字符向两边扩展找最长回文。

图示：

    s = "babad"

    ┌─────────────────────────────────────────┐
    │  从 i=1 ('a') 扩展:                   │
    │  左 'b', 右 'b' → 回文 "bab"         │
    │                                          │
    │  从 i=2 ('b') 扩展:                   │
    │  左 'a', 右 'a' → 回文 "aba"         │
    │                                          │
    │  最长: "bab" 或 "aba"                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n²)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

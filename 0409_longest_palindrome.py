"""
LeetCode 409. 最长回文串 (Longest Palindrome)

题目描述：
给定一个包含大写字母和小写字母的字符串 s，返回通过这些字母构造成的最长的回文串的长度。

示例：
输入：s = "abccccdd"
输出：7
"""


class Solution:
    def longestPalindrome(self, s: str) -> int:
        from collections import Counter
        count = Counter(s)
        length = 0
        has_odd = False

        for freq in count.values():
            length += freq // 2 * 2
            if freq % 2 == 1:
                has_odd = True

        return length + (1 if has_odd else 0)


def test():
    s = Solution()
    assert s.longestPalindrome("abccccdd") == 7
    print("✓ 测试1通过")
    assert s.longestPalindrome("a") == 1
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
统计每个字符出现次数，偶数次全部使用，奇数次使用 freq-1 次，最后如果有奇数字符可以加1（放在中间）。

图示：

    s = "abccccdd"

    ┌─────────────────────────────────────────┐
    │  频率统计:                             │
    │  a: 1, b: 1, c: 4, d: 2               │
    │                                          │
    │  计算:                                  │
    │  a: 1//2*2 = 0 (奇数，标记有奇数)     │
    │  b: 1//2*2 = 0 (奇数，标记有奇数)     │
    │  c: 4//2*2 = 4                         │
    │  d: 2//2*2 = 2                         │
    │                                          │
    │  长度 = 0+0+4+2 = 6                    │
    │  有奇数字符 → +1 = 7                   │
    │                                          │
    │  构造回文: "dccacd" 或 "ccaddc" 等    │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

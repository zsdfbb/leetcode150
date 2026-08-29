"""
LeetCode 76. 最小覆盖子串 (Minimum Window Substring)

题目描述：
给你一个字符串 s、一个字符串 t。返回 s 中涵盖 t 所有字符的最小子串。

示例：
输入：s = "ADOBECODEBANC", t = "ABC"
输出："BANC"
"""

from collections import Counter


class Solution:
    def minWindow(self, s: str, t: str) -> str:
        if not s or not t:
            return ""

        t_count = Counter(t)
        required = len(t_count)
        formed = 0
        window_counts = {}

        left = 0
        min_len = float('inf')
        min_left = 0

        for right in range(len(s)):
            char = s[right]
            window_counts[char] = window_counts.get(char, 0) + 1

            if char in t_count and window_counts[char] == t_count[char]:
                formed += 1

            while formed == required:
                if right - left + 1 < min_len:
                    min_len = right - left + 1
                    min_left = left

                left_char = s[left]
                window_counts[left_char] -= 1
                if left_char in t_count and window_counts[left_char] < t_count[left_char]:
                    formed -= 1
                left += 1

        return "" if min_len == float('inf') else s[min_left:min_left + min_len]


def test():
    s = Solution()
    assert s.minWindow("ADOBECODEBANC", "ABC") == "BANC"
    print("✓ 测试1通过")
    assert s.minWindow("a", "a") == "a"
    print("✓ 测试2通过")
    assert s.minWindow("a", "aa") == ""
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
滑动窗口。扩展右边界直到包含t所有字符，然后收缩左边界优化。

图示：

    s = "ADOBECODEBANC", t = "ABC"

    ┌─────────────────────────────────────────┐
    │  扩展右边界找到 "ADOBEC" (包含ABC)    │
    │  收缩左边界 → "DOBEC" (缺A)           │
    │  继续扩展 → "CODEBA" (包含ABC)        │
    │  收缩 → "ODEBANC" (仍包含ABC)         │
    │  收缩 → "BANC" (包含ABC，长度4)       │
    │                                          │
    │  最小窗口: "BANC"                      │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(k)，k是字符集大小
"""

if __name__ == "__main__":
    test()

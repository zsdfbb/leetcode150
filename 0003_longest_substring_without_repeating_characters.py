"""
LeetCode 3. 无重复字符的最长子串 (Longest Substring Without Repeating Characters)

题目描述：
给定一个字符串 s，请你找出其中不含有重复字符的最长子串的长度。

示例：
输入：s = "abcabcbb"
输出：3
"""


class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        char_set = set()
        left = 0
        max_len = 0

        for right in range(len(s)):
            while s[right] in char_set:
                char_set.remove(s[left])
                left += 1
            char_set.add(s[right])
            max_len = max(max_len, right - left + 1)

        return max_len


def test():
    s = Solution()
    assert s.lengthOfLongestSubstring("abcabcbb") == 3
    print("✓ 测试1通过")
    assert s.lengthOfLongestSubstring("bbbbb") == 1
    print("✓ 测试2通过")
    assert s.lengthOfLongestSubstring("pwwkew") == 3
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
滑动窗口+哈希集合。遇到重复字符时收缩左边界。

图示：

    s = "abcabcbb"

    ┌─────────────────────────────────────────┐
    │  right=0: 'a', 窗口="a", len=1        │
    │  right=1: 'b', 窗口="ab", len=2       │
    │  right=2: 'c', 窗口="abc", len=3      │
    │  right=3: 'a' 重复! 收缩到 'a' 之后  │
    │          窗口="bca", len=3             │
    │  ...                                    │
    │  最大长度 = 3                           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(min(n, 字符集大小))
"""

if __name__ == "__main__":
    test()

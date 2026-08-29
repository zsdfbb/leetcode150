"""
LeetCode 424. 替换后的最长重复字符 (Longest Repeating Character Replacement)

题目描述：
给你一个字符串 s 和一个整数 k。你可以选择字符串中的任一字符，
并将其更改为任何其他大写英文字符。该操作最多可执行 k 次。
在执行最多 k 次替换后，返回包含相同字母的最长子串的长度。

示例：
输入：s = "AABABBA", k = 1
输出：4
解释：将其中一个 'A' 替换为 'B'，结果为 "AABBBBA"，子串 "BBBB" 有最长长度 4。
"""

class Solution:
    def characterReplacement(self, s: str, k: int) -> int:
        count = {}
        left = 0
        max_freq = 0
        result = 0

        for right in range(len(s)):
            count[s[right]] = count.get(s[right], 0) + 1
            max_freq = max(max_freq, count[s[right]])

            while right - left + 1 - max_freq > k:
                count[s[left]] -= 1
                left += 1

            result = max(result, right - left + 1)

        return result


def test():
    s = Solution()

    # 测试1
    assert s.characterReplacement("AABABBA", 1) == 4
    print('✓ 测试1通过: "AABABBA", k=1 -> 4')

    # 测试2
    assert s.characterReplacement("ABAB", 2) == 4
    print('✓ 测试2通过: "ABAB", k=2 -> 4')

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
滑动窗口。窗口内需要替换的字符数 = 窗口长度 - 最高频字符数。
如果需要替换的数 > k，收缩窗口。

图示：

    s = "AABABBA", k = 1

    窗口扩展过程：
    ┌─────────────────────────────────────┐
    │  A A B A B B A                     │
    │  ↑                                 │
    │  窗口: "A" (长度1, max_freq=1)     │
    │  需替换: 1-1=0 <= 1 ✓             │
    └─────────────────────────────────────┘

    ┌─────────────────────────────────────┐
    │  A A B A B B A                     │
    │  ↑ ↑                               │
    │  窗口: "AA" (长度2, max_freq=2)    │
    │  需替换: 2-2=0 <= 1 ✓             │
    └─────────────────────────────────────┘

    ┌─────────────────────────────────────┐
    │  A A B A B B A                     │
    │  ↑ ↑ ↑                             │
    │  窗口: "AAB" (长度3, max_freq=2)   │
    │  需替换: 3-2=1 <= 1 ✓             │
    └─────────────────────────────────────┘

    ┌─────────────────────────────────────┐
    │  A A B A B B A                     │
    │  ↑ ↑ ↑ ↑                           │
    │  窗口: "AABA" (长度4, max_freq=3)  │
    │  需替换: 4-3=1 <= 1 ✓             │
    │  更新 result = 4                   │
    └─────────────────────────────────────┘

    ┌─────────────────────────────────────┐
    │  A A B A B B A                     │
    │    ↑ ↑ ↑ ↑ ↑                       │
    │  窗口: "ABABB" (长度5, max_freq=3) │
    │  需替换: 5-3=2 > 1 ✗ → 收缩       │
    └─────────────────────────────────────┘

关键点：
- max_freq 是窗口内出现次数最多的字符的次数
- 窗口长度 - max_freq = 需要替换的字符数
- 如果需要替换的数 > k，说明窗口太大，需要收缩

时间复杂度：O(n)
空间复杂度：O(1)（最多26个大写字母）
"""

if __name__ == "__main__":
    test()

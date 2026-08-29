"""
LeetCode 383. 赎金信 (Ransom Note)

题目描述：
给你两个字符串 ransomNote 和 magazine，判断 ransomNote 能不能由 magazine 里面的字符构成。
magazine 中的每个字符只能在 ransomNote 中使用一次。

示例：
输入：ransomNote = "a", magazine = "b"
输出：false
"""


class Solution:
    def canConstruct(self, ransomNote: str, magazine: str) -> bool:
        from collections import Counter
        count = Counter(magazine)

        for char in ransomNote:
            if count[char] <= 0:
                return False
            count[char] -= 1

        return True


def test():
    s = Solution()
    assert s.canConstruct("a", "b") == False
    print("✓ 测试1通过")
    assert s.canConstruct("aa", "ab") == False
    print("✓ 测试2通过")
    assert s.canConstruct("aa", "aab") == True
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
统计 magazine 字符频率，检查 ransomNote 字符是否足够。

图示：

    ransomNote = "aa", magazine = "aab"

    ┌─────────────────────────────────────────┐
    │  magazine 频率: {a:2, b:1}             │
    │                                          │
    │  消耗 'a': {a:1, b:1}                 │
    │  消耗 'a': {a:0, b:1}                 │
    │                                          │
    │  所有字符足够 → true                   │
    └─────────────────────────────────────────┘

时间复杂度：O(n + m)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

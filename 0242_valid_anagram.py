"""
LeetCode 242. 有效的字母异位词 (Valid Anagram)

题目描述：
给定两个字符串 s 和 t ，编写一个函数来判断 t 是否是 s 的字母异位词。

示例：
输入：s = "anagram", t = "nagaram"
输出：true
"""

class Solution:
    def isAnagram(self, s: str, t: str) -> bool:
        if len(s) != len(t):
            return False

        count = {}
        for char in s:
            count[char] = count.get(char, 0) + 1

        for char in t:
            if char not in count:
                return False
            count[char] -= 1
            if count[char] < 0:
                return False

        return True


def test():
    s = Solution()

    # 测试1
    assert s.isAnagram("anagram", "nagaram") == True
    print('✓ 测试1通过: "anagram" 和 "nagaram" 是异位词')

    # 测试2
    assert s.isAnagram("rat", "car") == False
    print('✓ 测试2通过: "rat" 和 "car" 不是异位词')

    # 测试3
    assert s.isAnagram("a", "ab") == False
    print('✓ 测试3通过: 长度不同')

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
统计每个字符出现的次数。异位词的字符频率必须完全相同。

图示：

    s = "anagram", t = "nagaram"

    统计 s 的字符频率：
    ┌─────────────────────────────┐
    │  a: 3                       │
    │  n: 1                       │
    │  g: 1                       │
    │  r: 1                       │
    │  m: 1                       │
    └─────────────────────────────┘

    遍历 t，逐个减少计数：
    ┌─────────────────────────────┐
    │  n: 1-1=0 ✓                 │
    │  a: 3-1=2 ✓                 │
    │  g: 1-1=0 ✓                 │
    │  a: 2-1=1 ✓                 │
    │  r: 1-1=0 ✓                 │
    │  a: 1-1=0 ✓                 │
    │  m: 1-1=0 ✓                 │
    │                             │
    │  所有计数归零 → 是异位词    │
    └─────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)（最多26个字母）
"""

if __name__ == "__main__":
    test()

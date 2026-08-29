"""
LeetCode 344. 反转字符串 (Reverse String)

题目描述：
编写一个函数，其作用是将输入的字符串反转过来。

示例：
输入：s = ["h","e","l","l","o"]
输出：["o","l","l","e","h"]
"""

from typing import List


class Solution:
    def reverseString(self, s: List[str]) -> None:
        left, right = 0, len(s) - 1
        while left < right:
            s[left], s[right] = s[right], s[left]
            left += 1
            right -= 1


def test():
    s = Solution()
    arr = ["h","e","l","l","o"]
    s.reverseString(arr)
    assert arr == ["o","l","l","e","h"]
    print("✓ 测试1通过")
    arr = ["H","a","n","n","a","h"]
    s.reverseString(arr)
    assert arr == ["h","a","n","n","a","H"]
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
双指针，左右交换。

图示：

    s = ["h", "e", "l", "l", "o"]

    ┌─────────────────────────────────────────┐
    │  初始: [h, e, l, l, o]                │
    │          ↑           ↑                  │
    │          L           R                  │
    │                                          │
    │  交换h,o: [o, e, l, l, h]             │
    │           ↑     ↑                       │
    │           L     R                       │
    │                                          │
    │  交换e,l: [o, l, l, e, h]             │
    │               ↑                         │
    │               L=R                       │
    │                                          │
    │  结果: ["o","l","l","e","h"]           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

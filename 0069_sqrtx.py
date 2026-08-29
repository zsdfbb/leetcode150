"""
LeetCode 69. x 的平方根 (Sqrt(x))

题目描述：
给你一个非负整数 x ，计算并返回 x 的 算术平方根。
返回的结果是一个整数，只保留整数部分，小数部分将被舍去。

示例：
输入：x = 8
输出：2
"""


class Solution:
    def mySqrt(self, x: int) -> int:
        if x < 2:
            return x

        left, right = 1, x // 2
        while left <= right:
            mid = (left + right) // 2
            if mid * mid == x:
                return mid
            elif mid * mid < x:
                left = mid + 1
            else:
                right = mid - 1

        return right


def test():
    s = Solution()

    # 测试1
    assert s.mySqrt(4) == 2
    print("✓ 测试1通过: sqrt(4) = 2")

    # 测试2
    assert s.mySqrt(8) == 2
    print("✓ 测试2通过: sqrt(8) = 2")

    # 测试3
    assert s.mySqrt(0) == 0
    print("✓ 测试3通过: sqrt(0) = 0")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
二分查找。在 [0, x/2] 范围内查找。

图示：

    x = 8

    ┌─────────────────────────────────────────┐
    │  left=1, right=4                       │
    │  mid=2, 2*2=4 < 8, left=3             │
    │  mid=3, 3*3=9 > 8, right=2            │
    │  left > right, 返回 right=2           │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

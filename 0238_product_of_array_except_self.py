"""
LeetCode 238. 除自身以外数组的乘积 (Product of Array Except Self)

题目描述：
给你一个整数数组 nums，返回数组 answer，其中 answer[i] 等于 nums 中除 nums[i] 之外其余各元素的乘积。
不能使用除法。

示例：
输入：nums = [1,2,3,4]
输出：[24,12,8,6]
"""

from typing import List


class Solution:
    def productExceptSelf(self, nums: List[int]) -> List[int]:
        n = len(nums)
        result = [1] * n

        left = 1
        for i in range(n):
            result[i] = left
            left *= nums[i]

        right = 1
        for i in range(n - 1, -1, -1):
            result[i] *= right
            right *= nums[i]

        return result


def test():
    s = Solution()
    assert s.productExceptSelf([1,2,3,4]) == [24,12,8,6]
    print("✓ 测试1通过")
    assert s.productExceptSelf([-1,1,0,-3,3]) == [0,0,9,0,0]
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
两次遍历。第一次存左边乘积，第二次乘上右边乘积。

图示：

    nums = [1, 2, 3, 4]

    ┌─────────────────────────────────────────┐
    │  第1遍(左乘积):                        │
    │  result = [1, 1, 2, 6]                │
    │                                          │
    │  第2遍(乘右乘积):                      │
    │  result[3] = 6 × 1 = 6                │
    │  result[2] = 2 × 4 = 8                │
    │  result[1] = 1 × 12 = 12              │
    │  result[0] = 1 × 24 = 24              │
    │                                          │
    │  结果: [24, 12, 8, 6]                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1) 不计输出数组
"""

if __name__ == "__main__":
    test()

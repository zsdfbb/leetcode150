"""
LeetCode 152. 乘积最大子数组 (Maximum Product Subarray)

题目描述：
给你一个整数数组 nums，请你找出数组中乘积最大的非空连续子数组（该子数组中至少包含一个数字），
并返回该子数组所对应的乘积。

示例：
输入：nums = [2,3,-2,4]
输出：6
"""

from typing import List


class Solution:
    def maxProduct(self, nums: List[int]) -> int:
        result = max(nums)
        cur_min, cur_max = 1, 1

        for num in nums:
            temp = cur_max * num
            cur_max = max(num, temp, cur_min * num)
            cur_min = min(num, temp, cur_min * num)
            result = max(result, cur_max)

        return result


def test():
    s = Solution()
    assert s.maxProduct([2,3,-2,4]) == 6
    print("✓ 测试1通过")
    assert s.maxProduct([-2,0,-1]) == 0
    print("✓ 测试2通过")
    assert s.maxProduct([-2]) == -2
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
动态规划，同时维护最大值和最小值（负数可能翻转）。

图示：

    nums = [2, 3, -2, 4]

    ┌─────────────────────────────────────────┐
    │  num=2:  cur_max=2,  cur_min=2         │
    │  num=3:  cur_max=6,  cur_min=2         │
    │  num=-2: cur_max=6,  cur_min=-12       │
    │          (3*-2=-6 < 2*-2=-4 < 6)       │
    │  num=4:  cur_max=24, cur_min=-48       │
    │          (6*4=24 > -12*4=-48)          │
    │                                          │
    │  结果: max(2, 6, 6, 24) = 24           │
    └─────────────────────────────────────────┘

    为什么需要维护最小值？
    ┌─────────────────────────────────────────┐
    │  负数 × 负数 = 正数                    │
    │  当前最小的负数 × 下一个负数可能最大   │
    │                                          │
    │  例如: [-2, -3]                         │
    │  -2 × -3 = 6 (最大乘积)               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

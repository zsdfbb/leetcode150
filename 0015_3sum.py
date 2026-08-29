"""
LeetCode 15. 三数之和 (3Sum)

题目描述：
给你一个整数数组 nums，判断是否存在三元组 [nums[i], nums[j], nums[k]]
满足 i != j、i != k 且 j != k，同时还满足 nums[i] + nums[j] + nums[k] == 0。
返回所有和为 0 且不重复的三元组。

示例：
输入：nums = [-1, 0, 1, 2, -1, -4]
输出：[[-1, -1, 2], [-1, 0, 1]]
"""

from typing import List


class Solution:
    def threeSum(self, nums: List[int]) -> List[List[int]]:
        nums.sort()
        result = []
        n = len(nums)

        for i in range(n - 2):
            if i > 0 and nums[i] == nums[i - 1]:
                continue

            left, right = i + 1, n - 1
            while left < right:
                total = nums[i] + nums[left] + nums[right]

                if total == 0:
                    result.append([nums[i], nums[left], nums[right]])
                    while left < right and nums[left] == nums[left + 1]:
                        left += 1
                    while left < right and nums[right] == nums[right - 1]:
                        right -= 1
                    left += 1
                    right -= 1
                elif total < 0:
                    left += 1
                else:
                    right -= 1

        return result


def test():
    s = Solution()

    # 测试1
    result = s.threeSum([-1, 0, 1, 2, -1, -4])
    assert sorted(result) == sorted([[-1, -1, 2], [-1, 0, 1]])
    print("✓ 测试1通过: [-1,0,1,2,-1,-4] -> [[-1,-1,2],[-1,0,1]]")

    # 测试2
    assert s.threeSum([0, 1, 1]) == []
    print("✓ 测试2通过: [0,1,1] -> []")

    # 测试3
    assert s.threeSum([0, 0, 0]) == [[0, 0, 0]]
    print("✓ 测试3通过: [0,0,0] -> [[0,0,0]]")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
排序 + 固定一个数 + 双指针找另外两个数。

图示：

    nums = [-1, 0, 1, 2, -1, -4]
    排序后: [-4, -1, -1, 0, 1, 2]

    固定 i=0 (nums[i]=-4):
    ┌─────────────────────────────────────┐
    │  -4 -1 -1  0  1  2                │
    │   i  L           R                │
    │                                     │
    │  -4 + (-1) + 2 = -3 < 0, L++     │
    │  -4 + (-1) + 2 = -3 < 0, L++     │
    │  -4 + 0 + 2 = -2 < 0, L++       │
    │  -4 + 1 + 2 = -1 < 0, L++       │
    │  L > R, 结束                       │
    └─────────────────────────────────────┘

    固定 i=1 (nums[i]=-1):
    ┌─────────────────────────────────────┐
    │  -4 -1 -1  0  1  2                │
    │      i  L        R                │
    │                                     │
    │  -1 + (-1) + 2 = 0 ✓ → 记录       │
    │  -1 + 0 + 2 = 1 > 0, R--         │
    │  -1 + 0 + 1 = 0 ✓ → 记录       │
    │  L > R, 结束                       │
    └─────────────────────────────────────┘

去重技巧：
1. 外层循环：跳过相同的 nums[i]
2. 内层循环：找到答案后跳过相同的 left 和 right

时间复杂度：O(n²)
空间复杂度：O(1)（不算输出）
"""

if __name__ == "__main__":
    test()

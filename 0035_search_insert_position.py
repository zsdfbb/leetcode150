"""
LeetCode 35. 搜索插入位置 (Search Insert Position)

题目描述：
给定一个排序数组和一个目标值，在数组中找到目标值，并返回其索引。如果目标值不存在于数组中，返回它将会被按顺序插入的位置。

示例：
输入：nums = [1,3,5,6], target = 5
输出：2
"""

from typing import List


class Solution:
    def searchInsert(self, nums: List[int], target: int) -> int:
        left, right = 0, len(nums) - 1

        while left <= right:
            mid = (left + right) // 2
            if nums[mid] == target:
                return mid
            elif nums[mid] < target:
                left = mid + 1
            else:
                right = mid - 1

        return left


def test():
    s = Solution()
    assert s.searchInsert([1,3,5,6], 5) == 2
    print("✓ 测试1通过")
    assert s.searchInsert([1,3,5,6], 2) == 1
    print("✓ 测试2通过")
    assert s.searchInsert([1,3,5,6], 7) == 4
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
标准二分查找，找不到时返回应该插入的位置。

图示：

    nums = [1, 3, 5, 6], target = 2

    ┌─────────────────────────────────────────┐
    │  left=0, right=3, mid=1               │
    │  nums[1]=3 > 2 → right=0              │
    │                                          │
    │  left=0, right=0, mid=0               │
    │  nums[0]=1 < 2 → left=1              │
    │                                          │
    │  left=1 > right=0 → 结束              │
    │  返回 left=1                           │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

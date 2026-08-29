"""
LeetCode 1. 两数之和 (Two Sum) - 哈希表解法

题目描述：
给定一个整数数组 nums 和一个整数目标值 target，
请你在该数组中找出和为目标值的那两个整数，并返回它们的数组下标。

示例：
输入：nums = [2, 7, 11, 15], target = 9
输出：[0, 1]
"""

from typing import List


class Solution:
    def twoSum(self, nums: List[int], target: int) -> List[int]:
        hash_map = {}
        for i, num in enumerate(nums):
            complement = target - num
            if complement in hash_map:
                return [hash_map[complement], i]
            hash_map[num] = i
        return []


def test():
    s = Solution()

    # 测试1
    assert s.twoSum([2, 7, 11, 15], 9) == [0, 1]
    print("✓ 测试1通过")

    # 测试2
    assert s.twoSum([3, 2, 4], 6) == [1, 2]
    print("✓ 测试2通过")

    # 测试3
    assert s.twoSum([3, 3], 6) == [0, 1]
    print("✓ 测试3通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
一边遍历一边存储。对于当前元素，查找是否已经存在互补值。

图示：

    nums = [2, 7, 11, 15], target = 9

    ┌─────────────────────────────────────┐
    │  i=0: num=2                        │
    │  complement = 9-2 = 7              │
    │  hash_map = {} → 没找到            │
    │  存入: {2: 0}                       │
    │                                      │
    │  i=1: num=7                        │
    │  complement = 9-7 = 2              │
    │  hash_map = {2: 0} → 找到！        │
    │  返回 [0, 1]                        │
    └─────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()

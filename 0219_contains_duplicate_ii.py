"""
LeetCode 219. 存在重复元素 II (Contains Duplicate II)

题目描述：
给你一个整数数组 nums 和一个整数 k，判断数组中是否存在两个不同的索引 i 和 j，
使得 nums[i] == nums[j]，并且 abs(i - j) <= k。

示例：
输入：nums = [1,2,3,1], k = 3
输出：true
"""

from typing import List


class Solution:
    def containsNearbyDuplicate(self, nums: List[int], k: int) -> bool:
        seen = {}
        for i, num in enumerate(nums):
            if num in seen and i - seen[num] <= k:
                return True
            seen[num] = i
        return False


def test():
    s = Solution()

    # 测试1
    assert s.containsNearbyDuplicate([1, 2, 3, 1], 3) == True
    print("✓ 测试1通过: [1,2,3,1], k=3 -> True")

    # 测试2
    assert s.containsNearbyDuplicate([1, 0, 1, 1], 1) == True
    print("✓ 测试2通过: [1,0,1,1], k=1 -> True")

    # 测试3
    assert s.containsNearbyDuplicate([1, 2, 3, 1, 2, 3], 2) == False
    print("✓ 测试3通过: [1,2,3,1,2,3], k=2 -> False")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
哈希表记录每个数字最后出现的位置。

图示：

    nums = [1, 2, 3, 1], k = 3

    ┌─────────────────────────────────────┐
    │  i=0: num=1, 不在seen中           │
    │       seen = {1: 0}               │
    │                                      │
    │  i=1: num=2, 不在seen中           │
    │       seen = {1: 0, 2: 1}         │
    │                                      │
    │  i=2: num=3, 不在seen中           │
    │       seen = {1: 0, 2: 1, 3: 2}   │
    │                                      │
    │  i=3: num=1, 在seen中！           │
    │       i - seen[1] = 3 - 0 = 3     │
    │       3 <= k=3 ✓                   │
    │       返回 True                     │
    └─────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()

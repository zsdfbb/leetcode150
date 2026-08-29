"""
LeetCode 189. 轮转数组 (Rotate Array)

题目描述：
给你一个数组，将数组中的元素向右轮转 k 个位置，其中 k 是非负数。

示例：
输入：nums = [1,2,3,4,5,6,7], k = 3
输出：[5,6,7,1,2,3,4]
"""

from typing import List


class Solution:
    def rotate(self, nums: List[int], k: int) -> None:
        n = len(nums)
        k %= n

        nums.reverse()
        nums[:k] = reversed(nums[:k])
        nums[k:] = reversed(nums[k:])


def test():
    s = Solution()
    nums = [1,2,3,4,5,6,7]
    s.rotate(nums, 3)
    assert nums == [5,6,7,1,2,3,4]
    print("✓ 测试1通过")

    nums = [-1,-100,3,99]
    s.rotate(nums, 2)
    assert nums == [3,99,-1,-100]
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
三次翻转。先整体翻转，再分别翻转前k个和后n-k个。

图示：

    nums = [1, 2, 3, 4, 5, 6, 7], k = 3

    ┌─────────────────────────────────────────┐
    │  第1步: 整体翻转                       │
    │  [7, 6, 5, 4, 3, 2, 1]                │
    │                                          │
    │  第2步: 翻转前k=3个                    │
    │  [5, 6, 7, 4, 3, 2, 1]                │
    │                                          │
    │  第3步: 翻转后n-k=4个                  │
    │  [5, 6, 7, 1, 2, 3, 4]                │
    │                                          │
    │  结果: [5, 6, 7, 1, 2, 3, 4]          │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

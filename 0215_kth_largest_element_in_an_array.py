"""
LeetCode 215. 数组中的第K个最大元素 (Kth Largest Element in an Array)

题目描述：
给定整数数组 nums 和整数 k，请返回数组中第 k 个最大的元素。
请注意，你需要找的是数组排序后的第 k 个最大的元素，而不是第 k 个不同的元素。

示例：
输入：nums = [3,2,1,5,6,4], k = 2
输出：5
"""

from typing import List
import heapq


class Solution:
    def findKthLargest(self, nums: List[int], k: int) -> int:
        return heapq.nlargest(k, nums)[-1]


def test():
    s = Solution()
    assert s.findKthLargest([3,2,1,5,6,4], 2) == 5
    print("✓ 测试1通过")
    assert s.findKthLargest([3,2,3,1,2,4,5,5,6], 4) == 4
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
使用最小堆维护k个最大元素。

图示：

    nums = [3, 2, 1, 5, 6, 4], k = 2

    ┌─────────────────────────────────────────┐
    │  构建大小为k的最小堆：                 │
    │  依次加入: 3, 2, 1 → 堆:[1,2,3]      │
    │  加入5: 5>1, 替换 → 堆:[2,3,5]       │
    │  加入6: 6>2, 替换 → 堆:[3,5,6]       │
    │  加入4: 4>3, 替换 → 堆:[4,5,6]       │
    │                                          │
    │  堆顶 = 4, 但这不是第2大              │
    │  实际: nlargest(2) = [6,5], 取[-1]=5  │
    └─────────────────────────────────────────┘

时间复杂度：O(n log k)
空间复杂度：O(k)
"""

if __name__ == "__main__":
    test()

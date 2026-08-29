"""
LeetCode 4. 寻找两个正序数组的中位数 (Median of Two Sorted Arrays)

题目描述：
给定两个大小分别为 m 和 n 的正序（从小到大）数组 nums1 和 nums2。
请你找出并返回这两个正序数组的中位数。算法的时间复杂度应该为 O(log (m+n))。

示例：
输入：nums1 = [1,3], nums2 = [2]
输出：2.0
"""

from typing import List


class Solution:
    def findMedianSortedArrays(self, nums1: List[int], nums2: List[int]) -> float:
        if len(nums1) > len(nums2):
            nums1, nums2 = nums2, nums1

        m, n = len(nums1), len(nums2)
        left, right = 0, m
        half_len = (m + n + 1) // 2

        while left <= right:
            i = (left + right) // 2
            j = half_len - i

            nums1_left = nums1[i - 1] if i > 0 else float('-inf')
            nums1_right = nums1[i] if i < m else float('inf')
            nums2_left = nums2[j - 1] if j > 0 else float('-inf')
            nums2_right = nums2[j] if j < n else float('inf')

            if nums1_left <= nums2_right and nums2_left <= nums1_right:
                if (m + n) % 2 == 1:
                    return max(nums1_left, nums2_left)
                else:
                    return (max(nums1_left, nums2_left) + min(nums1_right, nums2_right)) / 2
            elif nums1_left > nums2_right:
                right = i - 1
            else:
                left = i + 1

        return 0


def test():
    s = Solution()
    assert s.findMedianSortedArrays([1,3], [2]) == 2.0
    print("✓ 测试1通过")
    assert s.findMedianSortedArrays([1,2], [3,4]) == 2.5
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
二分查找。在较短数组上二分，将数组分成左右两部分，使左半部分的最大值 ≤ 右半部分的最小值。

图示：

    nums1 = [1, 3], nums2 = [2]

    ┌─────────────────────────────────────────┐
    │  总长度 3，中位数在第 2 个位置        │
    │                                          │
    │  分割: nums1[:1]=[1], nums1[1:]=[3]   │
    │        nums2[:1]=[2]                   │
    │                                          │
    │  左半: [1, 2]  右半: [3]              │
    │  max(左)=2, min(右)=3                 │
    │  2 ≤ 3 ✓                               │
    │                                          │
    │  中位数 = max(左) = 2                  │
    └─────────────────────────────────────────┘

时间复杂度：O(log(min(m, n)))
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

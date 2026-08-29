"""
LeetCode 300. 最长递增子序列 (Longest Increasing Subsequence)

题目描述：
给你一个整数数组 nums，找到其中最长严格递增子序列的长度。

示例：
输入：nums = [10,9,2,5,3,7,101,18]
输出：4
"""

from typing import List
import bisect


class Solution:
    def lengthOfLIS(self, nums: List[int]) -> int:
        tails = []

        for num in nums:
            pos = bisect.bisect_left(tails, num)
            if pos == len(tails):
                tails.append(num)
            else:
                tails[pos] = num

        return len(tails)


def test():
    s = Solution()
    assert s.lengthOfLIS([10,9,2,5,3,7,101,18]) == 4
    print("✓ 测试1通过")
    assert s.lengthOfLIS([0,1,0,3,2,3]) == 4
    print("✓ 测试2通过")
    assert s.lengthOfLIS([7,7,7,7,7]) == 1
    print("✓ 测试3通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
贪心+二分查找。维护一个 tails 数组，tails[i] 表示长度为 i+1 的递增子序列的最小末尾元素。

图示：

    nums = [10, 9, 2, 5, 3, 7, 101, 18]

    ┌─────────────────────────────────────────┐
    │  num=10: tails = [10]                  │
    │  num=9:  tails = [9]    (替换10)       │
    │  num=2:  tails = [2]    (替换9)        │
    │  num=5:  tails = [2, 5] (追加)        │
    │  num=3:  tails = [2, 3] (替换5)       │
    │  num=7:  tails = [2, 3, 7] (追加)     │
    │  num=101: tails = [2, 3, 7, 101] (追加)│
    │  num=18: tails = [2, 3, 7, 18] (替换) │
    │                                          │
    │  最终长度 = 4                           │
    │  一种LIS: [2, 3, 7, 18]               │
    └─────────────────────────────────────────┘

时间复杂度：O(n log n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()

"""
LeetCode 228. 汇总区间 (Summary Ranges)

题目描述：
给定一个无重复元素的整数数组 nums，返回区间表示的列表。
区间 [a,b] 应该按顺序输出。
如果两个区间相连或有重叠，则按顺序输出合并后的区间。

示例：
输入：nums = [0,1,2,4,5,7]
输出：["0->2","4->5","7"]
"""

from typing import List


class Solution:
    def summaryRanges(self, nums: List[int]) -> List[str]:
        if not nums:
            return []

        result = []
        start = 0

        for i in range(len(nums)):
            if i == len(nums) - 1 or nums[i] + 1 != nums[i + 1]:
                if start == i:
                    result.append(str(nums[start]))
                else:
                    result.append(f"{nums[start]}->{nums[i]}")
                start = i + 1

        return result


def test():
    s = Solution()

    # 测试1
    assert s.summaryRanges([0,1,2,4,5,7]) == ["0->2","4->5","7"]
    print("✓ 测试1通过")

    # 测试2
    assert s.summaryRanges([0,1,2,3,4]) == ["0->4"]
    print("✓ 测试2通过")

    # 测试3
    assert s.summaryRanges([0]) == ["0"]
    print("✓ 测试3通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
遍历数组，当发现不连续时，记录当前区间的开始和结束。

图示：

    nums = [0, 1, 2, 4, 5, 7]

    ┌─────────────────────────────────────────┐
    │  i=0: 0, start=0                       │
    │  i=1: 1, 连续                          │
    │  i=2: 2, 连续                          │
    │  i=3: 4, 不连续！                      │
    │       记录 "0->2", start=3              │
    │  i=4: 5, 连续                          │
    │  i=5: 7, 不连续！                      │
    │       记录 "4->5", start=5              │
    │  i=5: 是最后一个元素                    │
    │       记录 "7"                          │
    └─────────────────────────────────────────┘

    结果: ["0->2", "4->5", "7"]

时间复杂度：O(n)
空间复杂度：O(1)（不算输出）
"""

if __name__ == "__main__":
    test()

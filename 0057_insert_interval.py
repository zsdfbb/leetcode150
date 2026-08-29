"""
LeetCode 57. 插入区间 (Insert Interval)

题目描述：
给你一个 无重叠 的区间列表，按起始点排序。插入一个新区间。
如果有必要，合并重叠的区间。

示例：
输入：intervals = [[1,3],[6,9]], newInterval = [2,5]
输出：[[1,5],[6,9]]
"""

from typing import List


class Solution:
    def insert(self, intervals: List[List[int]], newInterval: List[int]) -> List[List[int]]:
        result = []
        i = 0
        n = len(intervals)

        while i < n and intervals[i][1] < newInterval[0]:
            result.append(intervals[i])
            i += 1

        while i < n and intervals[i][0] <= newInterval[1]:
            newInterval[0] = min(newInterval[0], intervals[i][0])
            newInterval[1] = max(newInterval[1], intervals[i][1])
            i += 1
        result.append(newInterval)

        while i < n:
            result.append(intervals[i])
            i += 1

        return result


def test():
    s = Solution()

    # 测试1
    assert s.insert([[1,3],[6,9]], [2,5]) == [[1,5],[6,9]]
    print("✓ 测试1通过")

    # 测试2
    assert s.insert([[1,2],[3,5],[6,7],[8,10],[12,16]], [4,8]) == [[1,2],[3,10],[12,16]]
    print("✓ 测试2通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
分三个阶段处理：左边不重叠、中间重叠合并、右边不重叠。

图示：

    intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]]
    newInterval = [4, 8]

    ┌─────────────────────────────────────────┐
    │  阶段1: [1,2] 的 end=2 < 4             │
    │         直接添加到结果                  │
    │                                          │
    │  阶段2: [3,5] 的 start=3 <= 8           │
    │         合并: [min(4,3), max(8,5)]      │
    │              = [3, 8]                   │
    │                                          │
    │  [6,7] 的 start=6 <= 8                  │
    │  合并: [min(3,6), max(8,7)] = [3,8]    │
    │                                          │
    │  [8,10] 的 start=8 <= 8                 │
    │  合并: [min(3,8), max(8,10)] = [3,10]  │
    │                                          │
    │  阶段3: [12,16] 的 start=12 > 10        │
    │         直接添加到结果                  │
    └─────────────────────────────────────────┘

    结果: [[1,2],[3,10],[12,16]]

时间复杂度：O(n)
空间复杂度：O(1)（不算输出）
"""

if __name__ == "__main__":
    test()

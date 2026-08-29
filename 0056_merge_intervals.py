"""
LeetCode 56. 合并区间 (Merge Intervals)

题目描述：
以数组 intervals 表示若干个区间的集合，其中单个区间为 intervals[i] = [starti, endi]。
请你合并所有重叠的区间，返回一个不重叠的区间数组。

示例：
输入：intervals = [[1,3],[2,6],[8,10],[15,18]]
输出：[[1,6],[8,10],[15,18]]
"""

from typing import List


class Solution:
    def merge(self, intervals: List[List[int]]) -> List[List[int]]:
        intervals.sort(key=lambda x: x[0])
        merged = [intervals[0]]

        for start, end in intervals[1:]:
            if start <= merged[-1][1]:
                merged[-1][1] = max(merged[-1][1], end)
            else:
                merged.append([start, end])

        return merged


def test():
    s = Solution()
    assert s.merge([[1,3],[2,6],[8,10],[15,18]]) == [[1,6],[8,10],[15,18]]
    print("✓ 测试1通过")
    assert s.merge([[1,4],[4,5]]) == [[1,5]]
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
按起始点排序，依次合并重叠区间。

图示：

    intervals = [[1,3], [2,6], [8,10], [15,18]]

    ┌─────────────────────────────────────────┐
    │  排序后: [1,3], [2,6], [8,10], [15,18]│
    │                                          │
    │  [1,3] 和 [2,6]: 2<=3, 合并→[1,6]    │
    │  [1,6] 和 [8,10]: 8>6, 不合并        │
    │  [8,10] 和 [15,18]: 15>10, 不合并    │
    │                                          │
    │  结果: [[1,6], [8,10], [15,18]]       │
    └─────────────────────────────────────────┘

时间复杂度：O(n log n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()

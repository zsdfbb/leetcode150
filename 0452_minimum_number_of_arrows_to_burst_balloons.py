"""
LeetCode 452. 用最少数量的箭引爆气球 (Minimum Number of Arrows to Burst Balloons)

题目描述：
在坐标系中有一些气球，给你一个数组 points，其中 points[i] = [x_start, x_end] 表示直径在 x_start 和 x_end 之间的气球。
射一支箭沿着 x 轴从某点垂直向上，可以引爆 x 坐标在直径范围内的所有气球。
返回引爆所有气球所需的最小箭数。

示例：
输入：points = [[10,16],[2,8],[1,6],[7,12]]
输出：2
"""

from typing import List


class Solution:
    def findMinArrowShots(self, points: List[List[int]]) -> int:
        if not points:
            return 0

        points.sort(key=lambda x: x[1])
        arrows = 1
        end = points[0][1]

        for x_start, x_end in points[1:]:
            if x_start > end:
                arrows += 1
                end = x_end

        return arrows


def test():
    s = Solution()

    # 测试1
    assert s.findMinArrowShots([[10,16],[2,8],[1,6],[7,12]]) == 2
    print("✓ 测试1通过")

    # 测试2
    assert s.findMinArrowShots([[1,2],[3,4],[5,6],[7,8]]) == 4
    print("✓ 测试2通过")

    # 测试3
    assert s.findMinArrowShots([[1,2],[2,3],[3,4],[4,5]]) == 2
    print("✓ 测试3通过")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
按结束位置排序，尽量一支箭引爆更多气球。

图示：

    points = [[10,16],[2,8],[1,6],[7,12]]

    按结束位置排序：[[1,6],[2,8],[7,12],[10,16]]

    ┌─────────────────────────────────────────┐
    │  第1支箭：在 x=6 处发射               │
    │  引爆 [1,6] 和 [2,8]（有重叠）         │
    │                                          │
    │  [1,6]   [2,8]                         │
    │  ──────  ──────                        │
    │     ↑                                   │
    │    箭                                  │
    │                                          │
    │  第2支箭：在 x=12 处发射               │
    │  引爆 [7,12] 和 [10,16]（有重叠）      │
    │                                          │
    │        [7,12]    [10,16]               │
    │        ──────    ──────                │
    │              ↑                          │
    │             箭                          │
    └─────────────────────────────────────────┘

    总共需要 2 支箭

为什么按结束位置排序？
- 尽可能晚地射箭，可以引爆更多后续气球
- 贪心策略

时间复杂度：O(n log n)
空间复杂度：O(1)
"""

if __name__ == "__main__":
    test()

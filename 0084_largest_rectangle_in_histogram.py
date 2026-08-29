"""
LeetCode 84. 柱状图中最大的矩形 (Largest Rectangle in Histogram)

题目描述：
给定 n 个非负整数，用来表示柱状图中各个柱子的高度。每个柱子彼此相邻，且宽度为 1。
求在该柱状图中，能够勾勒出来的矩形的最大面积。

示例：
输入：heights = [2,1,5,6,2,3]
输出：10
"""

from typing import List


class Solution:
    def largestRectangleArea(self, heights: List[int]) -> int:
        stack = [-1]
        max_area = 0

        for i, h in enumerate(heights):
            while stack[-1] != -1 and heights[stack[-1]] > h:
                height = heights[stack.pop()]
                width = i - stack[-1] - 1
                max_area = max(max_area, height * width)
            stack.append(i)

        while stack[-1] != -1:
            height = heights[stack.pop()]
            width = len(heights) - stack[-1] - 1
            max_area = max(max_area, height * width)

        return max_area


def test():
    s = Solution()
    assert s.largestRectangleArea([2,1,5,6,2,3]) == 10
    print("✓ 测试1通过")
    assert s.largestRectangleArea([2,4]) == 4
    print("✓ 测试2通过")
    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
单调栈。维护一个递增的栈，当遇到较小值时计算之前柱子的面积。

图示：

    heights = [2, 1, 5, 6, 2, 3]

    ┌─────────────────────────────────────────┐
    │  栈: [-1]                              │
    │                                          │
    │  i=0, h=2: 栈顶-1, 压入0              │
    │  栈: [-1, 0]                           │
    │                                          │
    │  i=1, h=1: h[0]=2>1, 弹出0            │
    │  面积 = 2×(1-(-1)-1) = 2              │
    │  栈: [-1, 1]                           │
    │                                          │
    │  i=2, h=5: 压入2                      │
    │  栈: [-1, 1, 2]                        │
    │                                          │
    │  i=3, h=6: 压入3                      │
    │  栈: [-1, 1, 2, 3]                     │
    │                                          │
    │  i=4, h=2: 弹出3,2                     │
    │  面积 = 6×(4-2-1)=6                   │
    │  面积 = 5×(4-1-1)=10                  │
    │  栈: [-1, 1, 4]                        │
    │                                          │
    │  i=5, h=3: 压入5                      │
    │  栈: [-1, 1, 4, 5]                     │
    │                                          │
    │  结束，弹出剩余：                       │
    │  面积 = 3×(6-4-1)=3                   │
    │  面积 = 2×(6-1-1)=8                   │
    │  面积 = 1×(6-(-1)-1)=4                │
    │                                          │
    │  最大面积 = 10                          │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
"""

if __name__ == "__main__":
    test()

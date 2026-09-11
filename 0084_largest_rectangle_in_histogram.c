/*
LeetCode 84. 柱状图中最大的矩形 (Largest Rectangle in Histogram)

题目描述：
给定 n 个非负整数，用来表示柱状图中各个柱子的高度。每个柱子彼此相邻，且宽度为 1。
求在该柱状图中，能够勾勒出来的矩形的最大面积。

示例：
输入：heights = [2,1,5,6,2,3]
输出：10
*/
#include <stdio.h>
#include <stdlib.h>

int largestRectangleArea(int* heights, int heightsSize) {
    int *stack = malloc(((size_t)heightsSize + 1) * sizeof(int));
    int top = 0;
    stack[top++] = -1;
    int max_area = 0;

    for (int i = 0; i < heightsSize; i++) {
        while (stack[top - 1] != -1 && heights[stack[top - 1]] > heights[i]) {
            int height = heights[stack[--top]];
            int width = i - (stack[top - 1]) - 1;
            int area = height * width;
            if (area > max_area) max_area = area;
        }
        stack[top++] = i;
    }

    while (stack[top - 1] != -1) {
        int height = heights[stack[--top]];
        int width = heightsSize - (stack[top - 1]) - 1;
        int area = height * width;
        if (area > max_area) max_area = area;
    }

    free(stack);
    return max_area;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int h1[] = {2, 1, 5, 6, 2, 3};
    CHECK(largestRectangleArea(h1, 6) == 10);
    printf("✓ 测试1通过: [2,1,5,6,2,3] -> 10\n");

    int h2[] = {2, 4};
    CHECK(largestRectangleArea(h2, 2) == 4);
    printf("✓ 测试2通过: [2,4] -> 4\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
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
*/
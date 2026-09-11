/*
LeetCode 42. 接雨水 (Trapping Rain Water)

题目描述：
给定 n 个非负整数表示每个宽度为 1 的柱子的高度图，计算按此排列的柱子，下雨之后能接多少水。

示例：
输入：height = [0,1,0,2,1,0,1,3,2,1,2,1]
输出：6
*/
#include <stdio.h>
#include <stdlib.h>

int trap(int* height, int heightSize) {
    if (heightSize == 0) return 0;

    int left = 0, right = heightSize - 1;
    int left_max = height[left], right_max = height[right];
    int water = 0;

    while (left < right) {
        if (left_max < right_max) {
            left++;
            left_max = left_max > height[left] ? left_max : height[left];
            water += left_max - height[left];
        } else {
            right--;
            right_max = right_max > height[right] ? right_max : height[right];
            water += right_max - height[right];
        }
    }

    return water;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int h1[] = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    CHECK(trap(h1, 12) == 6);
    printf("✓ 测试1通过\n");

    int h2[] = {4, 2, 0, 3, 2, 5};
    CHECK(trap(h2, 6) == 9);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针。维护左右最大高度，水位 = min(左最大, 右最大) - 当前高度。

图示：

    height = [0,1,0,2,1,0,1,3,2,1,2,1]

    ┌─────────────────────────────────────────┐
    │  位置:  0 1 2 3 4 5 6 7 8 9 10 11     │
    │  高度:  0 1 0 2 1 0 1 3 2 1 2  1      │
    │  积水:  0 0 1 0 1 2 1 0 0 1 0  0      │
    │                                          │
    │  总积水 = 1+1+2+1+1 = 6               │
    └─────────────────────────────────────────┘

    双指针过程：
    ┌─────────────────────────────────────────┐
    │  left=0, right=11                      │
    │  left_max=0, right_max=1              │
    │                                          │
    │  left_max < right_max → 移动left      │
    │  left=1: left_max=1, 无积水           │
    │  left=2: left_max=1, 积水=1-0=1      │
    │  left=3: left_max=2, 无积水           │
    │  ...                                    │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
/*
LeetCode 11. 盛最多水的容器 (Container With Most Water)

题目描述：
给定一个长度为 n 的整数数组 height。其中 height[i] 表示第 i 条线的高度。
找出其中的两条线，使得它们与 x 轴共同构成的容器可以容纳最多的水。
返回容器可以储存的最大水量。

示例：
输入: height = [1,8,6,2,5,4,8,3,7]
输出: 49
*/
#include <stdio.h>

int maxArea(int* height, int heightSize) {
    int left = 0, right = heightSize - 1;
    int max_water = 0;

    while (left < right) {
        int h = height[left] < height[right] ? height[left] : height[right];
        int water = h * (right - left);
        if (water > max_water) max_water = water;

        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }
    return max_water;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int h1[] = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    CHECK(maxArea(h1, 9) == 49);
    printf("✓ 测试1通过\n");

    int h2[] = {1, 1};
    CHECK(maxArea(h2, 2) == 1);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针。每次移动较短的那条线，因为移动较长的不会增加面积。

图示：

    height = [1, 8, 6, 2, 5, 4, 8, 3, 7]

    ┌─────────────────────────────────────────┐
    │  初始: left=0(1), right=8(7)          │
    │  面积 = min(1,7) × 8 = 8             │
    │                                          │
    │  left++ (1→8): 面积=min(8,7)×7=49    │
    │  right-- (7→3): 面积=min(8,3)×6=18   │
    │  ...                                    │
    │                                          │
    │  最大面积 = 49                          │
    └─────────────────────────────────────────┘

    为什么移动较短的？
    ┌─────────────────────────────────────────┐
    │  面积 = min(h[L], h[R]) × (R-L)       │
    │                                          │
    │  如果 h[L] < h[R]:                     │
    │  移动R: min不变, 宽度减小 → 面积减小  │
    │  移动L: min可能增大, 宽度减小         │
    │                                          │
    │  所以移动较短的才可能增大面积         │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
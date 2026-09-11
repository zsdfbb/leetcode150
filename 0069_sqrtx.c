/*
LeetCode 69. x 的平方根 (Sqrt(x))

题目描述：
给你一个非负整数 x ，计算并返回 x 的 算术平方根。
返回的结果是一个整数，只保留整数部分，小数部分将被舍去。

示例：
输入：x = 8
输出：2
*/
#include <stdio.h>

int mySqrt(int x) {
    if (x < 2) return x;

    int left = 1, right = x / 2;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        /* 用 long long 避免 mid*mid 溢出 */
        long long sq = (long long)mid * mid;
        if (sq == x) return mid;
        else if (sq < x) left = mid + 1;
        else right = mid - 1;
    }

    return right;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(mySqrt(4) == 2);
    printf("✓ 测试1通过: sqrt(4) = 2\n");

    CHECK(mySqrt(8) == 2);
    printf("✓ 测试2通过: sqrt(8) = 2\n");

    CHECK(mySqrt(0) == 0);
    printf("✓ 测试3通过: sqrt(0) = 0\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
二分查找。在 [1, x/2] 范围内查找。

图示：

    x = 8

    ┌─────────────────────────────────────────┐
    │  left=1, right=4                       │
    │  mid=2, 2*2=4 < 8, left=3             │
    │  mid=3, 3*3=9 > 8, right=2            │
    │  left > right, 返回 right=2           │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
*/
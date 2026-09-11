/*
LeetCode 172. 阶乘后的零 (Factorial Trailing Zeroes)

题目描述：
给定一个整数 n，返回 n! 结果中尾随零的个数。

示例：
输入: n = 5
输出: 1
解释: 5! = 120，有一个尾随零
*/
#include <stdio.h>

int trailingZeroes(int n) {
    int count = 0;
    while (n >= 5) {
        n /= 5;
        count += n;
    }
    return count;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(trailingZeroes(5) == 1);
    printf("✓ 测试1通过: 5! = 120, 1个零\n");

    CHECK(trailingZeroes(0) == 0);
    printf("✓ 测试2通过: 0! = 1, 0个零\n");

    CHECK(trailingZeroes(10) == 2);
    printf("✓ 测试3通过: 10! = 3628800, 2个零\n");

    CHECK(trailingZeroes(25) == 6);
    printf("✓ 测试4通过: 25! 有6个零\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
尾随零来自 10 = 2 × 5。统计因子5的个数。

图示：

    n = 25

    ┌─────────────────────────────────────────┐
    │  统计5的因子个数：                      │
    │                                          │
    │  25 ÷ 5 = 5  (有5个5的倍数)           │
    │  25 ÷ 25 = 1 (有1个25的倍数)          │
    │                                          │
    │  总共 = 5 + 1 = 6                       │
    │                                          │
    │  验证：25! = 15511210043330985984...   │
    │         尾随零个数 = 6 ✓               │
    └─────────────────────────────────────────┘

    为什么只统计5？
    ┌─────────────────────────────────────────┐
    │  在阶乘中，2的因子比5多很多            │
    │  所以尾随零的个数由5的因子个数决定     │
    └─────────────────────────────────────────┘

时间复杂度：O(log n)
空间复杂度：O(1)
*/
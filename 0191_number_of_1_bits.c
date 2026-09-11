/*
LeetCode 191. 位1的个数 (Number of 1 Bits)

题目描述：
编写一个函数，输入是一个无符号整数（以二进制串的形式），返回其二进制表达式中数字位数为 '1' 的个数。

示例：
输入: n = 11 (二进制为 1011)
输出: 3
*/
#include <stdio.h>
#include <stdint.h>

int hammingWeight(uint32_t n) {
    int count = 0;
    while (n) {
        count++;
        n &= n - 1;
    }
    return count;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1 */
    CHECK(hammingWeight(11u) == 3);
    printf("✓ 测试1通过: 11 (1011) -> 3\n");

    /* 测试2 */
    CHECK(hammingWeight(128u) == 1);
    printf("✓ 测试2通过: 128 (10000000) -> 1\n");

    /* 测试3 */
    CHECK(hammingWeight(2147483645u) == 30);
    printf("✓ 测试3通过: 2147483645 -> 30\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
Brian Kernighan 算法。n & (n-1) 会清除最右边的 1。

图示：

    n = 11 (二进制: 1011)

    ┌─────────────────────────────────────────┐
    │  n = 1011, n-1 = 1010                 │
    │  n & (n-1) = 1010, count = 1          │
    │                                          │
    │  n = 1010, n-1 = 1001                 │
    │  n & (n-1) = 1000, count = 2          │
    │                                          │
    │  n = 1000, n-1 = 0111                 │
    │  n & (n-1) = 0000, count = 3          │
    │                                          │
    │  n = 0, 结束                            │
    │  结果 = 3                               │
    └─────────────────────────────────────────┘

时间复杂度：O(1)（最多32次循环）
空间复杂度：O(1)
*/
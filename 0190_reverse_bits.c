/*
LeetCode 190. 颠倒二进制位 (Reverse Bits)

题目描述：
颠倒给定的 32 位无符号整数的二进制位。

示例：
输入: n = 00000010100101000001111010011100
输出: 964176192 (00111001011110000010100101000000)
*/
#include <stdio.h>
#include <stdint.h>

uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result = (result << 1) | (n & 1u);
        n >>= 1;
    }
    return result;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1 */
    CHECK(reverseBits(0b00000010100101000001111010011100u) == 964176192u);
    printf("✓ 测试1通过\n");

    /* 测试2 */
    CHECK(reverseBits(0b11111111111111111111111111111101u) == 3221225471u);
    printf("✓ 测试2通过\n");

    /* 测试3: 0 */
    CHECK(reverseBits(0u) == 0u);
    printf("✓ 测试3通过: 0 -> 0\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
逐位提取 n 的最低位，添加到结果的最高位。

图示：

    n = 00000010100101000001111010011100

    ┌─────────────────────────────────────────┐
    │  循环 32 次：                           │
    │                                          │
    │  result = result << 1 | (n & 1)        │
    │  n = n >> 1                             │
    │                                          │
    │  每次操作：                              │
    │  1. result 左移一位                     │
    │  2. 取 n 的最低位                       │
    │  3. 添加到 result                       │
    │  4. n 右移一位                          │
    └─────────────────────────────────────────┘

时间复杂度：O(1)（固定32位）
空间复杂度：O(1)
*/
/*
LeetCode 137. 只出现一次的数字 II (Single Number II)

题目描述：
给你一个整数数组 nums，除某个元素只出现一次以外，其余每个元素均出现三次。找出那个只出现了一次的元素。

示例：
输入：nums = [2,2,3,2]
输出：3
*/
#include <stdio.h>
#include <stdlib.h>

int singleNumber(int* nums, int numsSize) {
    int ones = 0;
    int twos = 0;

    for (int i = 0; i < numsSize; i++) {
        ones = (ones ^ nums[i]) & ~twos;
        twos = (twos ^ nums[i]) & ~ones;
    }

    return ones;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int n1[] = {2, 2, 3, 2};
    CHECK(singleNumber(n1, 4) == 3);
    printf("✓ 测试1通过\n");

    int n2[] = {0, 1, 0, 1, 0, 1, 99};
    CHECK(singleNumber(n2, 7) == 99);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
位运算。用两个状态变量 ones 和 twos 记录每位出现1次和2次的情况。

图示：

    nums = [2, 2, 3, 2] (二进制: 10, 10, 11, 10)

    ┌─────────────────────────────────────────┐
    │  逐位统计：                             │
    │                                          │
    │  第0位: 0,0,1,0 → 出现1次 → 1         │
    │  第1位: 1,1,1,1 → 出现4次 → 0         │
    │                                          │
    │  结果: 01 = 3                           │
    └─────────────────────────────────────────┘

    位运算状态机：
    ┌─────────────────────────────────────────┐
    │  状态: 00 → 01 → 10 → 00              │
    │  (无)  (1次) (2次) (3次归零)          │
    │                                          │
    │  ones = (ones ^ num) & ~twos           │
    │  twos = (twos ^ num) & ~ones           │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
/*
LeetCode 66. 加一 (Plus One)

题目描述：
给定一个由整数组成的非空数组所表示的非负整数，在该数的基础上加一。
最高位数字存放在数组的首位。数组中每个元素只存储单个数字。
假设除了整数 0 之外，这个整数不会以零开头。

示例：
输入：digits = [1,2,3]
输出：[1,2,4]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int* plusOne(int* digits, int digitsSize, int* returnSize) {
    for (int i = digitsSize - 1; i >= 0; i--) {
        if (digits[i] < 9) {
            digits[i] += 1;
            int *res = malloc((size_t)digitsSize * sizeof(int));
            memcpy(res, digits, (size_t)digitsSize * sizeof(int));
            *returnSize = digitsSize;
            return res;
        }
        digits[i] = 0;
    }

    /* 所有位都是9: 需要进位, 结果比原数组长一位 */
    int *res = malloc(((size_t)digitsSize + 1) * sizeof(int));
    res[0] = 1;
    memset(res + 1, 0, (size_t)digitsSize * sizeof(int));
    *returnSize = digitsSize + 1;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int size;
    int *r;

    int d1[] = {1, 2, 3};
    r = plusOne(d1, 3, &size);
    CHECK(size == 3 && eq(r, (int[]){1, 2, 4}, 3));
    free(r);
    printf("✓ 测试1通过: [1,2,3] -> [1,2,4]\n");

    int d2[] = {4, 3, 2, 1};
    r = plusOne(d2, 4, &size);
    CHECK(size == 4 && eq(r, (int[]){4, 3, 2, 2}, 4));
    free(r);
    printf("✓ 测试2通过: [4,3,2,1] -> [4,3,2,2]\n");

    int d3[] = {9};
    r = plusOne(d3, 1, &size);
    CHECK(size == 2 && eq(r, (int[]){1, 0}, 2));
    free(r);
    printf("✓ 测试3通过: [9] -> [1,0]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
从末尾开始加1，如果当前位小于9直接加1返回，否则置0继续。

图示：

    digits = [1, 2, 3]

    ┌─────────────────────────────────────────┐
    │  从末尾开始：                           │
    │  digits[2] = 3 < 9                     │
    │  digits[2] = 3 + 1 = 4                 │
    │  返回 [1, 2, 4]                        │
    └─────────────────────────────────────────┘

    digits = [9, 9, 9]

    ┌─────────────────────────────────────────┐
    │  digits[2] = 9, 置0, 进位             │
    │  digits[1] = 9, 置0, 进位             │
    │  digits[0] = 9, 置0, 进位             │
    │                                          │
    │  所有位都是9，返回 [1, 0, 0, 0]        │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)（不算输出数组）
*/
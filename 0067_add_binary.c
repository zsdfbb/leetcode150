/*
LeetCode 67. 二进制求和 (Add Binary)

题目描述：
给你两个二进制字符串 a 和 b，以二进制字符串的形式返回它们的和。

示例：
输入：a = "11", b = "1"
输出："100"
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* addBinary(char* a, char* b) {
    int m = (int)strlen(a), n = (int)strlen(b);
    int max = m > n ? m : n;
    /* 结果最多 max(m,n)+1 位二进制数字 */
    char *res = malloc((size_t)max + 2);

    int i = m - 1, j = n - 1, carry = 0, pos = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res[pos++] = (char)('0' + sum % 2);
        carry = sum / 2;
    }
    res[pos] = '\0';

    /* 反转为最终结果 */
    for (int l = 0, r = pos - 1; l < r; l++, r--) {
        char t = res[l];
        res[l] = res[r];
        res[r] = t;
    }
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *r = addBinary("11", "1");
    CHECK(strcmp(r, "100") == 0);
    free(r);
    printf("✓ 测试1通过: 11 + 1 = 100\n");

    r = addBinary("1010", "1011");
    CHECK(strcmp(r, "10101") == 0);
    free(r);
    printf("✓ 测试2通过: 1010 + 1011 = 10101\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
从末尾开始逐位相加，处理进位。

图示：

    a = "11", b = "1"

    ┌─────────────────────────────────────────┐
    │  位置:  1  0                            │
    │  a:     1  1                            │
    │  b:        1                            │
    │                                          │
    │  位置0: 1+1+0(进位) = 2                 │
    │         写0，进位1                      │
    │                                          │
    │  位置1: 1+0+1(进位) = 2                 │
    │         写0，进位1                      │
    │                                          │
    │  进位1: 写1                             │
    │                                          │
    │  结果: "100"                            │
    └─────────────────────────────────────────┘

时间复杂度：O(max(m, n))
空间复杂度：O(max(m, n))
*/
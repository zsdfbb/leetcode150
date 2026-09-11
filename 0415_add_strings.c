/*
LeetCode 415. 字符串相加 (Add Strings)

题目描述：
给定两个以字符串形式表示的非负整数 num1 和 num2，返回 num1 和 num2 的和。
结果也以字符串形式表示。

示例：
输入: num1 = "11", num2 = "123"
输出: "134"
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* addStrings(char* num1, char* num2) {
    int n1 = (int)strlen(num1), n2 = (int)strlen(num2);
    int cap = (n1 > n2 ? n1 : n2) + 3;          /* 最多多一位进位 + '\0' */
    char *buf = malloc((size_t)cap);
    int idx = 0, carry = 0;
    int i = n1 - 1, j = n2 - 1;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += num1[i--] - '0';
        if (j >= 0) sum += num2[j--] - '0';
        buf[idx++] = (char)('0' + sum % 10);
        carry = sum / 10;
    }

    /* 结果目前是逆序，反转 */
    for (int a = 0, b = idx - 1; a < b; a++, b--) {
        char t = buf[a];
        buf[a] = buf[b];
        buf[b] = t;
    }
    buf[idx] = '\0';
    return buf;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *r;

    r = addStrings("11", "123");
    CHECK(strcmp(r, "134") == 0);
    free(r);
    printf("✓ 测试1通过\n");

    r = addStrings("456", "77");
    CHECK(strcmp(r, "533") == 0);
    free(r);
    printf("✓ 测试2通过\n");

    r = addStrings("0", "0");
    CHECK(strcmp(r, "0") == 0);
    free(r);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
从末尾开始逐位相加，类似加法竖式。

图示：

    num1 = "11", num2 = "123"

    ┌─────────────────────────────────────────┐
    │      1  1                               │
    │   + 1  2  3                             │
    │   ───────                               │
    │   1  3  4                               │
    │                                          │
    │  从右往左：                              │
    │  1+3=4, 进位0                           │
    │  1+2=3, 进位0                           │
    │  0+1=1, 进位0                           │
    │                                          │
    │  结果: "134"                            │
    └─────────────────────────────────────────┘

时间复杂度：O(max(m, n))
空间复杂度：O(max(m, n))
*/
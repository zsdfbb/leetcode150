/*
LeetCode 6. Z 字形变换 (Zigzag Conversion)

题目描述：
将一个给定字符串 s 根据给定的行数 numRows ，以从上往下、从左到右进行 Z 字形排列。
比如输入字符串为 "PAYPALISHIRING" 行数为 3 时，排列如下：
P   A   H   N
A P L S I I G
Y   I   R
之后，你的输出需要从左往右逐行读取，产生一个新字符串："PAHNAPLSIIGYIR"。

示例：
输入: s = "PAYPALISHIRING", numRows = 3
输出: "PAHNAPLSIIGYIR"

输入: s = "PAYPALISHIRING", numRows = 4
输出: "PINALSIGYAHRPI"
解释：
P     I    N
A   L S  I G
Y A   H R
P     I
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* convert(char *s, int numRows) {
    int n = (int)strlen(s);
    if (numRows == 1 || numRows >= n) {
        char *res = malloc((size_t)n + 1);
        strcpy(res, s);
        return res;
    }

    /* 每行用一个动态缓冲收集字符 */
    char **rows = malloc((size_t)numRows * sizeof(char*));
    int *len = calloc((size_t)numRows, sizeof(int));
    int cap = 16;
    for (int i = 0; i < numRows; i++) {
        rows[i] = malloc((size_t)cap);
    }

    int cur = 0, step = -1;
    for (int i = 0; i < n; i++) {
        if (len[cur] + 1 >= cap) {
            cap *= 2;
            for (int r = 0; r < numRows; r++) {
                char *tmp = realloc(rows[r], (size_t)cap);
                rows[r] = tmp;
            }
        }
        rows[cur][len[cur]++] = s[i];
        if (cur == 0 || cur == numRows - 1) step = -step;
        cur += step;
    }

    char *res = malloc((size_t)n + 1);
    int pos = 0;
    for (int r = 0; r < numRows; r++) {
        memcpy(res + pos, rows[r], (size_t)len[r]);
        pos += len[r];
        free(rows[r]);
    }
    res[n] = '\0';
    free(rows);
    free(len);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *r;

    r = convert("PAYPALISHIRING", 3);
    CHECK(strcmp(r, "PAHNAPLSIIGYIR") == 0);
    free(r);
    printf("✓ 测试1通过: PAYPALISHIRING/3 -> PAHNAPLSIIGYIR\n");

    r = convert("PAYPALISHIRING", 4);
    CHECK(strcmp(r, "PINALSIGYAHRPI") == 0);
    free(r);
    printf("✓ 测试2通过: PAYPALISHIRING/4 -> PINALSIGYAHRPI\n");

    r = convert("A", 1);
    CHECK(strcmp(r, "A") == 0);
    free(r);
    printf("✓ 测试3通过: numRows=1 边界\n");

    r = convert("AB", 1);
    CHECK(strcmp(r, "AB") == 0);
    free(r);
    printf("✓ 测试4通过: numRows=1 边界\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
按行模拟。维护一个当前行号 cur 与方向 step（向下 +1 / 向上 -1）。
到达第一行或最后一行时翻转方向。

图示：

    s = "PAYPALISHIRING", numRows = 4

    ┌─────────────────────────────────────────┐
    │  P     I    N                          │
    │  A   L S  I G                          │
    │  Y A   H R                              │
    │  P     I                                │
    │                                         │
    │  行号轨迹:                               │
    │  字符: P A Y P A L I S H I R I N G     │
    │  行号: 0 1 2 3 2 1 0 1 2 3 2 1 0 1 2   │
    │  方向: ↓ ↓ ↓ ↑ ↑ ↑ ↑ ↓ ↓ ↓ ↑ ↑ ↑ ↑ ↓  │
    │                                         │
    │  按行拼接:                               │
    │  row0: P  + I + N          = "PIN"     │
    │  row1: A  + L + S + I + G  = "ALSIG"   │
    │  row2: Y  + A + H + R      = "YAHR"    │
    │  row3: P  + I              = "PI"      │
    │                                         │
    │  结果: "PIN" + "ALSIG" + "YAHR" + "PI" │
    │       = "PINALSIGYAHRPI"               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)，n 为 s 的长度。
空间复杂度：O(n)，rows 数组与结果串的总字符数。
*/
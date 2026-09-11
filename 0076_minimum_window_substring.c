/*
LeetCode 76. 最小覆盖子串 (Minimum Window Substring)

题目描述：
给你一个字符串 s、一个字符串 t。返回 s 中涵盖 t 所有字符的最小子串。

示例：
输入：s = "ADOBECODEBANC", t = "ABC"
输出："BANC"
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

char* minWindow(char* s, char* t) {
    if (!s[0] || !t[0]) {
        char *empty = malloc(1);
        empty[0] = '\0';
        return empty;
    }

    /* 需求表: need[c] > 0 表示 t 需要该字符及数量 */
    int need[128] = {0};
    int need_count = 0;
    for (char *p = t; *p; p++)
        if (need[(unsigned char)*p]++ == 0) need_count++;

    int window[128] = {0};
    int formed = 0;
    int min_len = INT_MAX;
    int min_left = 0;
    int left = 0;
    int n = (int)strlen(s);

    for (int right = 0; right < n; right++) {
        unsigned char c = (unsigned char)s[right];
        window[c]++;
        if (need[c] > 0 && window[c] == need[c]) formed++;

        while (formed == need_count) {
            int len = right - left + 1;
            if (len < min_len) {
                min_len = len;
                min_left = left;
            }
            unsigned char lc = (unsigned char)s[left];
            window[lc]--;
            if (need[lc] > 0 && window[lc] < need[lc]) formed--;
            left++;
        }
    }

    if (min_len == INT_MAX) {
        char *empty = malloc(1);
        empty[0] = '\0';
        return empty;
    }

    char *res = malloc((size_t)min_len + 1);
    memcpy(res, s + min_left, (size_t)min_len);
    res[min_len] = '\0';
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *r = minWindow("ADOBECODEBANC", "ABC");
    CHECK(strcmp(r, "BANC") == 0);
    free(r);
    printf("✓ 测试1通过\n");

    r = minWindow("a", "a");
    CHECK(strcmp(r, "a") == 0);
    free(r);
    printf("✓ 测试2通过\n");

    r = minWindow("a", "aa");
    CHECK(strcmp(r, "") == 0);
    free(r);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
滑动窗口。扩展右边界直到包含t所有字符，然后收缩左边界优化。

图示：

    s = "ADOBECODEBANC", t = "ABC"

    ┌─────────────────────────────────────────┐
    │  扩展右边界找到 "ADOBEC" (包含ABC)    │
    │  收缩左边界 → "DOBEC" (缺A)           │
    │  继续扩展 → "CODEBA" (包含ABC)        │
    │  收缩 → "ODEBANC" (仍包含ABC)         │
    │  收缩 → "BANC" (包含ABC，长度4)       │
    │                                          │
    │  最小窗口: "BANC"                      │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(k)，k是字符集大小
*/
/*
LeetCode 5. 最长回文子串 (Longest Palindromic Substring)

题目描述：
给你一个字符串 s，找到 s 中最长的回文子串。

示例：
输入: s = "babad"
输出: "bab"
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* longestPalindrome(char *s) {
    int n = (int)strlen(s);
    int start = 0, max_len = 0;

    for (int i = 0; i < n; i++) {
        /* 奇数长度回文: 以 i 为中心 */
        int l = i, r = i;
        while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
        int len = r - l - 1;
        if (len > max_len) { max_len = len; start = l + 1; }

        /* 偶数长度回文: 以 i 与 i+1 之间为中心 */
        l = i; r = i + 1;
        while (l >= 0 && r < n && s[l] == s[r]) { l--; r++; }
        len = r - l - 1;
        if (len > max_len) { max_len = len; start = l + 1; }
    }

    char *res = malloc((size_t)max_len + 1);
    strncpy(res, s + start, (size_t)max_len);
    res[max_len] = '\0';
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *r;

    r = longestPalindrome("babad");
    CHECK(strcmp(r, "bab") == 0 || strcmp(r, "aba") == 0);
    free(r);
    printf("✓ 测试1通过\n");

    r = longestPalindrome("cbbd");
    CHECK(strcmp(r, "bb") == 0);
    free(r);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
中心扩展法。从每个字符向两边扩展找最长回文。

图示：

    s = "babad"

    ┌─────────────────────────────────────────┐
    │  从 i=1 ('a') 扩展:                   │
    │  左 'b', 右 'b' → 回文 "bab"         │
    │                                          │
    │  从 i=2 ('b') 扩展:                   │
    │  左 'a', 右 'a' → 回文 "aba"         │
    │                                          │
    │  最长: "bab" 或 "aba"                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n²)
空间复杂度：O(1)
*/
/*
LeetCode 28. 找出字符串中第一个匹配项的下标 (Find the Index of the First Occurrence in a String)

题目描述：
给你两个字符串 haystack 和 needle ，请你在 haystack 字符串中找出 needle 字符串出现的第一个位置（下标从 0 开始）。
如果不存在，则返回 -1 。

示例：
输入：haystack = "sadbutsad", needle = "sad"
输出：0
解释："sad" 在下标 0 和 6 处匹配。第一个匹配项的下标是 0 。

输入：haystack = "leetcode", needle = "leeto"
输出：-1
解释："leeto" 没有在 "leetcode" 中出现，所以返回 -1 。
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int strStr(char* haystack, char* needle) {
    if (needle[0] == '\0') return 0;

    int n = (int)strlen(haystack);
    int m = (int)strlen(needle);
    if (m > n) return -1;

    /* 构建 next 数组（最长相等前后缀长度表） */
    int *nxt = malloc(sizeof(int) * (size_t)m);
    int j = 0;
    nxt[0] = 0;
    for (int i = 1; i < m; i++) {
        while (j > 0 && needle[i] != needle[j]) j = nxt[j - 1];
        if (needle[i] == needle[j]) j++;
        nxt[i] = j;
    }

    /* KMP 主过程 */
    j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && haystack[i] != needle[j]) j = nxt[j - 1];
        if (haystack[i] == needle[j]) j++;
        if (j == m) {
            free(nxt);
            return i - m + 1;
        }
    }

    free(nxt);
    return -1;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(strStr("sadbutsad", "sad") == 0);
    printf("✓ 测试1通过: sadbutsad 中第一个 sad 在下标 0\n");

    CHECK(strStr("leetcode", "leeto") == -1);
    printf("✓ 测试2通过: leetcode 中没有 leeto\n");

    CHECK(strStr("hello", "ll") == 2);
    printf("✓ 测试3通过: hello 中 ll 在下标 2\n");

    CHECK(strStr("a", "a") == 0);
    printf("✓ 测试4通过: 单字符边界\n");

    CHECK(strStr("abc", "") == 0);
    printf("✓ 测试5通过: 空 needle 边界\n");

    CHECK(strStr("abc", "d") == -1);
    printf("✓ 测试6通过: 单字符不匹配\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
KMP 算法。先对 needle 算 next 数组（每个位置之前的最长相等前后缀长度），
主串与模式串失配时，用 next 把模式串"滑"到正确的位置，不必回退主串。

图示：

    haystack = "sadbutsad", needle = "sad"

    ┌─────────────────────────────────────────┐
    │  needle = "sad" 的 next 表：           │
    │  i   : 0 1 2                            │
    │  ch  : s a d                            │
    │  nxt : 0 0 0                            │
    │                                         │
    │  主串匹配过程：                          │
    │  i=0: haystack[0]='s' = needle[0]='s' │
    │       j=1                               │
    │  i=1: 'a' vs 'a' → j=2                 │
    │  i=2: 'd' vs 'd' → j=3 == m, 命中！   │
    │  返回 i - m + 1 = 0                    │
    └─────────────────────────────────────────┘

    next 数组把"暴力回退"的 O(nm) 优化为 O(n+m)。

时间复杂度：O(n + m)
空间复杂度：O(m)，n 是 haystack 长度，m 是 needle 长度（next 表只占 m）。
*/

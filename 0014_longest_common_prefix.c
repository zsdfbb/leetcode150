/*
LeetCode 14. 最长公共前缀 (Longest Common Prefix)

题目描述：
编写一个函数来查找字符串数组中的最长公共前缀。
如果不存在公共前缀，返回空字符串 ""。

示例：
输入: strs = ["flower","flow","flight"]
输出: "fl"

输入: strs = ["dog","racecar","car"]
输出: ""
解释: 输入不存在公共前缀。
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* longestCommonPrefix(char** strs, int strsSize) {
    if (strsSize == 0) {
        char *empty = malloc(1);
        empty[0] = '\0';
        return empty;
    }
    for (int i = 0; strs[0][i] != '\0'; i++) {
        char c = strs[0][i];
        for (int j = 1; j < strsSize; j++) {
            if (strs[j][i] != c) {
                char *res = malloc((size_t)i + 1);
                memcpy(res, strs[0], (size_t)i);
                res[i] = '\0';
                return res;
            }
        }
    }
    char *res = malloc(strlen(strs[0]) + 1);
    strcpy(res, strs[0]);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char *s1[] = {"flower", "flow", "flight"};
    char *r = longestCommonPrefix(s1, 3);
    CHECK(strcmp(r, "fl") == 0);
    free(r);
    printf("✓ 测试1通过\n");

    char *s2[] = {"dog", "racecar", "car"};
    r = longestCommonPrefix(s2, 3);
    CHECK(strcmp(r, "") == 0);
    free(r);
    printf("✓ 测试2通过\n");

    char *s3[] = {"interspace", "interstellar", "interstate"};
    r = longestCommonPrefix(s3, 3);
    CHECK(strcmp(r, "inters") == 0);
    free(r);
    printf("✓ 测试3通过\n");

    char *s4[] = {"unused"};
    r = longestCommonPrefix(s4, 0);
    CHECK(strcmp(r, "") == 0);
    free(r);
    printf("✓ 测试4通过: 空数组边界\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
纵向扫描。依次比较所有字符串的第 i 个字符，一旦出现不一致，立即返回前缀。

图示：

    strs = ["flower", "flow", "flight"]

    ┌─────────────────────────────────────────┐
    │  位置 i:   0   1   2   3   4   5      │
    │  flower:   f   l   o   w   e   r      │
    │  flow  :   f   l   o   w              │
    │  flight:   f   l   i   g   h   t      │
    │                                         │
    │  i=0: f==f==f → 继续                  │
    │  i=1: l==l==l → 继续                  │
    │  i=2: o==o vs i ✗ → 返回 "fl"        │
    └─────────────────────────────────────────┘

    比较顺序：把第一个字符串作为基准，逐列向下比对所有其他字符串。

时间复杂度：O(S)，S 是所有字符串的字符总数（最坏情况每个字符都比到末尾）。
空间复杂度：O(1)（除了返回值外不使用额外空间）。
*/
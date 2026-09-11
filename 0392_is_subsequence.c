/*
LeetCode 392. 判断子序列 (Is Subsequence)

题目描述：
给定字符串 s 和 t ，判断 s 是否为 t 的子序列。
字符串的一个子序列是原始字符串删除一些（也可以不删除）字符而不改变剩余字符相对位置形成的新字符串。
（例如，"ace" 是 "abcde" 的一个子序列，而 "aec" 不是）。

示例：
输入: s = "abc", t = "ahbgdc"
输出: true

输入: s = "axc", t = "ahbgdc"
输出: false
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool isSubsequence(char* s, char* t) {
    int i = 0, j = 0;
    while (s[i] && t[j]) {
        if (s[i] == t[j]) i++;  /* 字符匹配则推进 s 的指针 */
        j++;                    /* 不匹配也推进 t 的指针 */
    }
    /* 若 i 走完了 s，说明 s 的每个字符都在 t 中按顺序出现过 */
    return s[i] == '\0';
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(isSubsequence("abc", "ahbgdc") == true);
    printf("✓ 测试1通过: 'abc' 是 'ahbgdc' 的子序列\n");

    CHECK(isSubsequence("axc", "ahbgdc") == false);
    printf("✓ 测试2通过: 'axc' 不是 'ahbgdc' 的子序列\n");

    CHECK(isSubsequence("", "ahbgdc") == true);
    printf("✓ 测试3通过: 空串是任意串的子序列\n");

    CHECK(isSubsequence("abc", "abc") == true);
    printf("✓ 测试4通过: 'abc' 是 'abc' 的子序列\n");

    CHECK(isSubsequence("abcd", "abc") == false);
    printf("✓ 测试5通过: 长度更长时不是子序列\n");

    CHECK(isSubsequence("abc", "abd") == false);
    printf("✓ 测试6通过: 同长度不同则不是子序列\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针。i 指向 s 当前要匹配的字符，j 沿 t 扫描。当 s[i] == t[j] 时说明
匹配上一个字符，i 前进一步；无论如何 j 都要前进。最终若 i 走完整个 s，
则 s 是 t 的子序列。

图示：

    s = "abc", t = "ahbgdc"

    ┌─────────────────────────────────────────┐
    │  s:   a  b  c                           │
    │        ↑                                │
    │        i                                │
    │                                          │
    │  t:   a  h  b  g  d  c                  │
    │        ↑                                │
    │        j                                │
    │                                          │
    │  j=0: s[0]='a' == t[0]='a' → i=1, j=1 │
    │  j=1: s[1]='b' != t[1]='h' → j=2      │
    │  j=2: s[1]='b' == t[2]='b' → i=2, j=3 │
    │  j=3: s[2]='c' != t[3]='g' → j=4      │
    │  j=4: s[2]='c' != t[4]='d' → j=5      │
    │  j=5: s[2]='c' == t[5]='c' → i=3, j=6 │
    │                                          │
    │  i == len(s) == 3，返回 True           │
    └─────────────────────────────────────────┘

    反例 s = "axc", t = "ahbgdc"：

    ┌─────────────────────────────────────────┐
    │  s:   a  x  c                           │
    │        ↑                                │
    │        i                                │
    │                                          │
    │  t:   a  h  b  g  d  c                  │
    │        ↑                                │
    │        j                                │
    │                                          │
    │  j=0: 'a' == 'a' → i=1, j=1           │
    │  j=1: 'x' != 'h' → j=2                │
    │  j=2: 'x' != 'b' → j=3                │
    │  j=3: 'x' != 'g' → j=4                │
    │  j=4: 'x' != 'd' → j=5                │
    │  j=5: 'x' != 'c' → j=6                │
    │                                          │
    │  i = 1 < 3，循环结束，返回 False       │
    └─────────────────────────────────────────┘

时间复杂度：O(|t|) — j 最多遍历 t 一次
空间复杂度：O(1) — 仅用两个指针
*/
/*
LeetCode 151. 翻转字符串里的单词 (Reverse Words in a String)

题目描述：
给你一个字符串 s ，请你反转字符串中单词的顺序。
单词是由非空格字符组成的字符串。s 中至少存在一个单词。
反转后的字符串中单词之间用单个空格分隔，且字符串首尾不含空格。

示例：
输入：s = "the sky is blue"
输出："blue is sky the"

输入：s = "  hello world  "
输出："world hello"
*/
#include <stdio.h>
#include <string.h>

char* reverseWords(char* s) {
    int n = (int)strlen(s);

    /* 第1步: 原地压缩空格 — 去掉首尾空格, 单词间只留一个空格 */
    int w = 0; /* 写指针, 始终不越过读指针 i, 可原地写 */
    int i = 0;
    while (i < n) {
        while (i < n && s[i] == ' ') i++;
        if (i >= n) break;
        if (w > 0) s[w++] = ' ';
        while (i < n && s[i] != ' ') s[w++] = s[i++];
    }
    s[w] = '\0';
    int len = w;

    /* 第2步: 整个字符串反转 */
    for (int a = 0, b = len - 1; a < b; a++, b--) {
        char t = s[a];
        s[a] = s[b];
        s[b] = t;
    }

    /* 第3步: 局部反转每个单词, 恢复单词内部顺序 */
    i = 0;
    while (i < len) {
        while (i < len && s[i] == ' ') i++;
        if (i >= len) break;
        int start = i;
        while (i < len && s[i] != ' ') i++;
        int end = i - 1;
        for (int a = start, b = end; a < b; a++, b--) {
            char t = s[a];
            s[a] = s[b];
            s[b] = t;
        }
    }
    return s;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char s1[] = "the sky is blue";
    CHECK(strcmp(reverseWords(s1), "blue is sky the") == 0);
    printf("✓ 测试1通过: the sky is blue -> blue is sky the\n");

    char s2[] = "  hello world  ";
    CHECK(strcmp(reverseWords(s2), "world hello") == 0);
    printf("✓ 测试2通过: 首尾多余空格被剥除\n");

    char s3[] = "a good   example";
    CHECK(strcmp(reverseWords(s3), "example good a") == 0);
    printf("✓ 测试3通过: 中间多空格自动折叠\n");

    char s4[] = "single";
    CHECK(strcmp(reverseWords(s4), "single") == 0);
    printf("✓ 测试4通过: 单单词边界\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
用 split 把字符串按空白切成单词列表，reverse 反转，' '.join 重新拼接。
(C 版: 原地三步 — 压缩空格 → 整体反转 → 局部反转每个单词。)

图示：

    s = "  the sky   is blue  "

    ┌─────────────────────────────────────────┐
    │  压缩空格    → "the sky is blue"       │
    │  整体反转    → "eulb si yks eht"       │
    │  逐词反转    → "blue is sky the"       │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)（Rust 版用于中间单词数组; C 版 O(1) 额外空间）
*/
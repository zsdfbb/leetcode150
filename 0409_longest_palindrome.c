/*
LeetCode 409. 最长回文串 (Longest Palindrome)

题目描述：
给定一个包含大写字母和小写字母的字符串 s，返回通过这些字母构造成的最长的回文串的长度。

示例：
输入: s = "abccccdd"
输出: 7
*/
#include <stdio.h>
#include <stdlib.h>

int longestPalindrome(char* s) {
    int count[128] = {0};
    for (int i = 0; s[i]; i++)
        count[(unsigned char)s[i]]++;

    int length = 0;
    int has_odd = 0;
    for (int i = 0; i < 128; i++) {
        length += (count[i] / 2) * 2;   /* 偶数次全部使用，奇数次使用 freq-1 次 */
        if (count[i] % 2 == 1) has_odd = 1;
    }
    /* 如果有奇数字符可以加 1（放在中间） */
    return length + has_odd;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(longestPalindrome("abccccdd") == 7);
    printf("✓ 测试1通过\n");

    CHECK(longestPalindrome("a") == 1);
    printf("✓ 测试2通过\n");

    CHECK(longestPalindrome("bb") == 2);
    printf("✓ 测试3通过: 全偶数 \"bb\" -> 2\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
统计每个字符出现次数，偶数次全部使用，奇数次使用 freq-1 次，最后如果有奇数字符可以加1（放在中间）。

图示：

    s = "abccccdd"

    ┌─────────────────────────────────────────┐
    │  频率统计:                             │
    │  a: 1, b: 1, c: 4, d: 2               │
    │                                          │
    │  计算:                                  │
    │  a: 1//2*2 = 0 (奇数，标记有奇数)     │
    │  b: 1//2*2 = 0 (奇数，标记有奇数)     │
    │  c: 4//2*2 = 4                         │
    │  d: 2//2*2 = 2                         │
    │                                          │
    │  长度 = 0+0+4+2 = 6                    │
    │  有奇数字符 → +1 = 7                   │
    │                                          │
    │  构造回文: "dccacd" 或 "ccaddc" 等    │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
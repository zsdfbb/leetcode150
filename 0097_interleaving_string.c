/*
LeetCode 97. 交错字符串 (Interleaving String)

题目描述：
给定三个字符串 s1、s2、s3，请你帮忙验证 s3 是否是由 s1 和 s2 交错形成的。
交错：s3 的所有字符都来自 s1 和 s2，且 s1 和 s2 的字符在 s3 中交替出现。

示例：
输入：s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"
输出：true
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

bool isInterleave(char* s1, char* s2, char* s3) {
    int m = (int)strlen(s1);
    int n = (int)strlen(s2);
    if (m + n != (int)strlen(s3)) return false;

    // dp[i][j] 表示 s1 前 i 个字符和 s2 前 j 个字符能否交错形成 s3 前 i+j 个字符
    int cols = n + 1;
    bool *dp = calloc((size_t)(m + 1) * (size_t)cols, sizeof(bool));
    dp[0] = true;

    for (int i = 1; i <= m; i++) {
        dp[i * cols + 0] = dp[(i - 1) * cols + 0] && s1[i - 1] == s3[i - 1];
    }
    for (int j = 1; j <= n; j++) {
        dp[0 * cols + j] = dp[0 * cols + (j - 1)] && s2[j - 1] == s3[j - 1];
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            dp[i * cols + j] =
                (dp[(i - 1) * cols + j] && s1[i - 1] == s3[i + j - 1]) ||
                (dp[i * cols + (j - 1)] && s2[j - 1] == s3[i + j - 1]);
        }
    }

    bool result = dp[m * cols + n];
    free(dp);
    return result;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(isInterleave("aabcc", "dbbca", "aadbbcbcac") == true);
    printf("✓ 测试1通过: s3 = aadbbcbcac -> true\n");

    CHECK(isInterleave("aabcc", "dbbca", "aadbbbaccc") == false);
    printf("✓ 测试2通过: s3 = aadbbbaccc -> false\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
二维DP。dp[i][j] 表示 s1 的前 i 个字符和 s2 的前 j 个字符能否交错形成 s3 的前 i+j 个字符。

图示：

    s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"

    ┌─────────────────────────────────────────┐
    │  检查 s3 的每个字符来自 s1 还是 s2     │
    │                                          │
    │  s3[0]='a' ← s1[0]='a' ✓              │
    │  s3[1]='a' ← s1[1]='a' ✓              │
    │  s3[2]='d' ← s2[0]='d' ✓              │
    │  s3[3]='b' ← s2[1]='b' ✓              │
    │  s3[4]='b' ← s2[2]='b' ✓              │
    │  s3[5]='c' ← s1[2]='c' ✓              │
    │  ...                                     │
    └─────────────────────────────────────────┘

    状态转移：
    ┌─────────────────────────────────────────┐
    │  dp[i][j] 有两种来源：                   │
    │  ① 来自 s1: dp[i-1][j] 且 s1[i-1]==s3[i+j-1]│
    │  ② 来自 s2: dp[i][j-1] 且 s2[j-1]==s3[i+j-1]│
    │                                          │
    │  任一成立即为 true                       │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n)
*/
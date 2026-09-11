/*
LeetCode 72. 编辑距离 (Edit Distance)

题目描述：
给你两个单词 word1 和 word2，请返回将 word1 转换成 word2 所使用的最少操作数。
你可以对一个单词进行三种操作：插入一个字符、删除一个字符、替换一个字符。

示例：
输入：word1 = "horse", word2 = "ros"
输出：3
解释：horse -> rorse (替换) -> rose (删除) -> ros (删除)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int minDistance(char* word1, char* word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    int *dp = malloc((size_t)(m + 1) * (n + 1) * sizeof(int));

#define D(i, j) dp[(i) * (n + 1) + (j)]

    for (int i = 0; i <= m; i++) D(i, 0) = i;   /* 全部删除 */
    for (int j = 0; j <= n; j++) D(0, j) = j;   /* 全部插入 */

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (word1[i - 1] == word2[j - 1]) {
                D(i, j) = D(i - 1, j - 1);
            } else {
                int a = D(i - 1, j - 1), b = D(i - 1, j), c = D(i, j - 1);
                int mn = a < b ? a : b;
                if (c < mn) mn = c;
                D(i, j) = 1 + mn;
            }
        }
    }

    int r = D(m, n);
#undef D
    free(dp);
    return r;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(minDistance("horse", "ros") == 3);
    printf("✓ 测试1通过: horse -> ros = 3\n");

    CHECK(minDistance("intention", "execution") == 5);
    printf("✓ 测试2通过: intention -> execution = 5\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
二维动态规划。dp[i][j] 表示 word1[0:i] 转换成 word2[0:j] 的最少操作数。

图示：

    word1 = "horse", word2 = "ros"

    dp 表格（行=word1，列=word2）：

    ┌─────────────────────────────────────────┐
    │      ""  r   o   s                     │
    │  ""  0   1   2   3                     │
    │  h   1   1   2   3                     │
    │  o   2   2   1   2                     │
    │  r   3   2   2   2                     │
    │  s   4   3   3   2                     │
    │  e   5   4   4   3                     │
    └─────────────────────────────────────────┘

    状态转移：
    ┌─────────────────────────────────────────┐
    │  如果 word1[i] == word2[j]:            │
    │      dp[i][j] = dp[i-1][j-1] (不用操作)│
    │                                          │
    │  否则：                                  │
    │      dp[i][j] = 1 + min(               │
    │          dp[i-1][j],    ← 删除          │
    │          dp[i][j-1],    ← 插入          │
    │          dp[i-1][j-1]   ← 替换          │
    │      )                                   │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n)
*/
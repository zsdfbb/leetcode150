/*
LeetCode 62. 不同路径 (Unique Paths)

题目描述：
一个机器人位于 m x n 网格的左上角，每次只能向下或向右移动一步。
机器人试图达到网格的右下角。问总共有多少条不同的路径？

示例：
输入：m = 3, n = 7
输出：28
*/
#include <stdio.h>
#include <stdlib.h>

int uniquePaths(int m, int n) {
    long long *dp = malloc((size_t)n * sizeof(long long));
    for (int j = 0; j < n; j++) dp[j] = 1;

    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            /* dp[i-1][j] 用上一轮的 dp[j] 替代
               dp[i][j] = dp[i][j-1] + dp[i-1][j] */
            dp[j] = dp[j - 1] + dp[j];

    long long r = dp[n - 1];
    free(dp);
    return (int)r;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(uniquePaths(3, 7) == 28);
    printf("✓ 测试1通过: 3x7 -> 28\n");

    CHECK(uniquePaths(3, 2) == 3);
    printf("✓ 测试2通过: 3x2 -> 3\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
动态规划。dp[j] 表示到达当前行第j列的路径数。

图示：

    m = 3, n = 3 的网格：

    ┌─────────────────────────────────────────┐
    │  1   1   1    ← 初始状态（第一行都是1）│
    │                                          │
    │  1   2   3    ← 第二行                  │
    │  1   3   6    ← 第三行                  │
    └─────────────────────────────────────────┘

    到达每个位置的路径数 = 上方 + 左方：

    ┌─────────────────────────────────────────┐
    │  [1, 1, 1]                              │
    │  [1, 1+1, 1+2] = [1, 2, 3]             │
    │  [1, 1+2, 3+3] = [1, 3, 6]             │
    │                                          │
    │  结果 = 6                               │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(n)（优化为一维数组）
*/
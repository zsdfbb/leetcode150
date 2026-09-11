/*
LeetCode 63. 不同路径 II (Unique Paths II)

题目描述：
一个机器人位于 m x n 网格的左上角，每次只能向下或向右移动一步。
网格中有些位置有障碍物，不能通过。计算从左上角到右下角有多少条不同路径。

示例：
输入：obstacleGrid = [[0,0,0],[0,1,0],[0,0,0]]
输出：2
*/
#include <stdio.h>
#include <stdlib.h>

int uniquePathsWithObstacles(int** obstacleGrid, int obstacleGridSize, int* obstacleGridColSize) {
    int m = obstacleGridSize, n = obstacleGridColSize[0];

    if (obstacleGrid[0][0] == 1 || obstacleGrid[m - 1][n - 1] == 1) return 0;

    long long *dp = calloc((size_t)n, sizeof(long long));
    dp[0] = 1;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (obstacleGrid[i][j] == 1)
                dp[j] = 0;
            else if (j > 0)
                dp[j] += dp[j - 1];
        }
    }

    long long r = dp[n - 1];
    free(dp);
    return (int)r;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int colSize1[1] = {3};
    int g1[3][3] = {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}};
    int *rows1[3] = {g1[0], g1[1], g1[2]};
    CHECK(uniquePathsWithObstacles(rows1, 3, colSize1) == 2);
    printf("✓ 测试1通过\n");

    int colSize2[1] = {2};
    int g2[2][2] = {{0, 1}, {0, 0}};
    int *rows2[2] = {g2[0], g2[1]};
    CHECK(uniquePathsWithObstacles(rows2, 2, colSize2) == 1);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
在不同路径I的基础上，遇到障碍物时路径数设为0。

图示：

    obstacleGrid = [[0, 0, 0],
                    [0, 1, 0],
                    [0, 0, 0]]

    ┌─────────────────────────────────────────┐
    │  1   1   1    ← 第一行                 │
    │                                          │
    │  1   0   1    ← 第二行中间有障碍       │
    │                                          │
    │  1   1   2    ← 第三行                 │
    │                                          │
    │  结果 = 2                               │
    └─────────────────────────────────────────┘

    路径1: 右→右→下→下
    路径2: 下→下→右→右

    注意：障碍物位置 dp 值为0，不影响其他位置

时间复杂度：O(m × n)
空间复杂度：O(n)
*/
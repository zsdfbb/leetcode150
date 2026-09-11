/*
LeetCode 120. 三角形最小路径和 (Triangle)

题目描述：
给定一个三角形 triangle，找出自顶向下的最小路径和。
每一步只能移动到下一行中相邻的结点上。

示例：
输入: triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
输出: 11
*/
#include <stdio.h>
#include <stdlib.h>

int minimumTotal(int** triangle, int triangleSize, int* triangleColSize) {
    if (triangleSize == 0) return 0;

    /* 一维 DP: 从最后一行开始自底向上 */
    int n = triangleColSize[triangleSize - 1];
    int *dp = malloc(n * sizeof(int));
    for (int j = 0; j < n; j++)
        dp[j] = triangle[triangleSize - 1][j];

    for (int i = triangleSize - 2; i >= 0; i--) {
        for (int j = 0; j <= i; j++) {
            int m = dp[j] < dp[j + 1] ? dp[j] : dp[j + 1];
            dp[j] = triangle[i][j] + m;
        }
    }

    int res = dp[0];
    free(dp);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int row0[] = {2};
    int row1[] = {3, 4};
    int row2[] = {6, 5, 7};
    int row3[] = {4, 1, 8, 3};
    int *tri[] = {row0, row1, row2, row3};
    int colsz[] = {1, 2, 3, 4};

    CHECK(minimumTotal(tri, 4, colsz) == 11);
    printf("✓ 测试1通过\n");

    int t0[] = {-10};
    int *t[] = {t0};
    int cs[] = {1};
    CHECK(minimumTotal(t, 1, cs) == -10);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
自底向上动态规划。从最后一行开始，每个位置取下方两个邻居的较小值。

图示：

    triangle = [[2],
                [3, 4],
                [6, 5, 7],
                [4, 1, 8, 3]]

    ┌─────────────────────────────────────────┐
    │  初始 dp = [4, 1, 8, 3] (最后一行)     │
    │                                          │
    │  倒数第二行：                           │
    │  dp[0] = 6 + min(4, 1) = 7             │
    │  dp[1] = 5 + min(1, 8) = 6             │
    │  dp[2] = 7 + min(8, 3) = 10            │
    │  dp = [7, 6, 10]                        │
    │                                          │
    │  倒数第三行：                           │
    │  dp[0] = 3 + min(7, 6) = 9             │
    │  dp[1] = 4 + min(6, 10) = 10           │
    │  dp = [9, 10]                           │
    │                                          │
    │  顶行：                                 │
    │  dp[0] = 2 + min(9, 10) = 11           │
    │                                          │
    │  结果 = 11                              │
    └─────────────────────────────────────────┘

时间复杂度：O(n²)，n 是三角形行数
空间复杂度：O(n)
*/
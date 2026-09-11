/*
LeetCode 221. 最大正方形 (Maximal Square)

题目描述：
在一个由 '0' 和 '1' 组成的二维矩阵内，找到只包含 '1' 的最大正方形，并返回其面积。

示例：
输入：matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
输出：4
*/
#include <stdio.h>
#include <stdlib.h>

int minimal(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

int maximalSquare(char** matrix, int matrixSize, int* matrixColSize) {
    int m = matrixSize;
    if (m == 0) return 0;
    int n = matrixColSize[0];

    /* dp[i][j] 表示以 (i,j) 为右下角的最大正方形边长，多一行一列避免边界判断 */
    int **dp = malloc((size_t)(m + 1) * sizeof(int*));
    for (int i = 0; i <= m; i++) {
        dp[i] = calloc((size_t)(n + 1), sizeof(int));
    }

    int max_side = 0;
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (matrix[i - 1][j - 1] == '1') {
                dp[i][j] = minimal(dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]) + 1;
                if (dp[i][j] > max_side) max_side = dp[i][j];
            }
        }
    }

    for (int i = 0; i <= m; i++) free(dp[i]);
    free(dp);

    return max_side * max_side;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char r0[] = {'1', '0', '1', '0', '0'};
    char r1[] = {'1', '0', '1', '1', '1'};
    char r2[] = {'1', '1', '1', '1', '1'};
    char r3[] = {'1', '0', '0', '1', '0'};
    char *matrix[4] = {r0, r1, r2, r3};
    int cols[4] = {5, 5, 5, 5};

    CHECK(maximalSquare(matrix, 4, cols) == 4);
    printf("✓ 测试1通过\n");

    char s0[] = {'0'};
    char *m1[1] = {s0};
    int c1[1] = {1};
    CHECK(maximalSquare(m1, 1, c1) == 0);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
dp[i][j] 表示以 (i,j) 为右下角的最大正方形边长。
dp[i][j] = min(上, 左, 左上) + 1

图示：

    matrix = [
        ["1","0","1","0","0"],
        ["1","0","1","1","1"],
        ["1","1","1","1","1"],
        ["1","0","0","1","0"]
    ]

    ┌─────────────────────────────────────────┐
    │  dp 表格：                              │
    │  0  0  0  0  0  0                      │
    │  0  1  0  1  0  0                      │
    │  0  1  0  1  1  1                      │
    │  0  1  1  1  2  2                      │
    │  0  1  0  0  1  0                      │
    │                                          │
    │  最大边长 = 2，面积 = 4                 │
    └─────────────────────────────────────────┘

    为什么取 min？
    ┌─────────────────────────────────────────┐
    │  要形成正方形，需要三个方向都有足够长度 │
    │                                          │
    │  左上  上                                 │
    │    *   *                                 │
    │    *   ● (i,j)                           │
    │    *   *                                 │
    │   左                                    │
    │                                          │
    │  dp[i][j] = min(dp[i-1][j],            │
    │                 dp[i][j-1],             │
    │                 dp[i-1][j-1]) + 1       │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n)
*/
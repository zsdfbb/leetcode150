/*
LeetCode 64. 最小路径和 (Minimum Path Sum)

题目描述：
给定一个包含非负整数的 m x n 网格 grid，请找出一条从左上角到右下角的路径，
使得路径上的数字总和为最小。

示例：
输入：grid = [[1,3,1],[1,5,1],[4,2,1]]
输出：7
*/
#include <stdio.h>
#include <stdlib.h>

int minPathSum(int** grid, int gridSize, int* gridColSize) {
    int m = gridSize, n = gridColSize[0];

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) continue;
            else if (i == 0) grid[i][j] += grid[i][j - 1];
            else if (j == 0) grid[i][j] += grid[i - 1][j];
            else {
                int up = grid[i - 1][j];
                int left = grid[i][j - 1];
                grid[i][j] += up < left ? up : left;
            }
        }
    }

    return grid[m - 1][n - 1];
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int colSize1[1] = {3};
    int g1[3][3] = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    int *r1[3] = {g1[0], g1[1], g1[2]};
    CHECK(minPathSum(r1, 3, colSize1) == 7);
    printf("✓ 测试1通过\n");

    int colSize2[1] = {3};
    int g2[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int *r2[2] = {g2[0], g2[1]};
    CHECK(minPathSum(r2, 2, colSize2) == 12);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
原地修改grid，每个位置的值 = 当前值 + min(上方, 左方)。

图示：

    grid = [[1, 3, 1],
            [1, 5, 1],
            [4, 2, 1]]

    ┌─────────────────────────────────────────┐
    │  原始:          累积最小和:             │
    │  1  3  1        1  4  5                 │
    │  1  5  1   →    2  7  6                 │
    │  4  2  1        6  8  7                 │
    │                                          │
    │  结果 = 7                               │
    └─────────────────────────────────────────┘

    计算过程：
    ┌─────────────────────────────────────────┐
    │  (0,0)=1: 起点，不变                    │
    │  (0,1)=3: 1+3=4 (只能从左)             │
    │  (0,2)=1: 4+1=5 (只能从左)             │
    │  (1,0)=1: 1+1=2 (只能从上)             │
    │  (1,1)=5: min(2,4)+5=7 (上或左)        │
    │  (1,2)=1: min(7,6)+1=6 (上或左)        │
    │  (2,0)=4: 2+4=6 (只能从上)             │
    │  (2,1)=2: min(6,7)+2=8 (上或左)        │
    │  (2,2)=1: min(8,6)+1=7 (上或左)        │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(1)（原地修改）
*/
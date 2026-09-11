/*
LeetCode 200. 岛屿数量 (Number of Islands)

题目描述：
给你一个由 '1'（陆地）和 '0'（水）组成的二维网格，请你计算网格中岛屿的数量。
岛屿总是被水包围，并且每座岛屿只能由水平方向和/或垂直方向上相邻的陆地连接形成。

示例：
输入: grid = [["1","1","1","1","0"],["1","1","0","1","0"],["1","1","0","0","0"],["0","0","0","0","0"]]
输出: 1
*/
#include <stdio.h>

static int g_rows, g_cols;

static void dfs(char **grid, int r, int c) {
    if (r < 0 || r >= g_rows || c < 0 || c >= g_cols || grid[r][c] != '1') return;
    grid[r][c] = '0';
    dfs(grid, r + 1, c);
    dfs(grid, r - 1, c);
    dfs(grid, r, c + 1);
    dfs(grid, r, c - 1);
}

int numIslands(char** grid, int gridSize, int* gridColSize) {
    if (gridSize == 0) return 0;
    g_rows = gridSize;
    g_cols = gridColSize[0];

    int count = 0;
    for (int i = 0; i < g_rows; i++) {
        for (int j = 0; j < g_cols; j++) {
            if (grid[i][j] == '1') {
                count++;
                dfs(grid, i, j);
            }
        }
    }
    return count;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    char g1_data[4][5] = {
        {'1','1','1','1','0'},
        {'1','1','0','1','0'},
        {'1','1','0','0','0'},
        {'0','0','0','0','0'},
    };
    char *g1[4] = {g1_data[0], g1_data[1], g1_data[2], g1_data[3]};
    int cols1[4] = {5, 5, 5, 5};
    CHECK(numIslands(g1, 4, cols1) == 1);
    printf("✓ 测试1通过\n");

    /* 重新构造 grid2 */
    char g2_data[4][5] = {
        {'1','1','0','0','0'},
        {'1','1','0','0','0'},
        {'0','0','1','0','0'},
        {'0','0','0','1','1'},
    };
    char *g2[4] = {g2_data[0], g2_data[1], g2_data[2], g2_data[3]};
    int cols2[4] = {5, 5, 5, 5};
    CHECK(numIslands(g2, 4, cols2) == 3);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
遍历网格，遇到'1'时DFS将整个岛屿淹没，计数+1。

图示：

    grid = [["1","1","0","0","0"],
            ["1","1","0","0","0"],
            ["0","0","1","0","0"],
            ["0","0","0","1","1"]]

    ┌─────────────────────────────────────────┐
    │  1 1 0 0 0    遍历到(0,0)='1'        │
    │  1 1 0 0 0    → DFS淹没整个岛屿      │
    │  0 0 1 0 0    → count = 1             │
    │  0 0 0 1 1                              │
    │                                          │
    │  继续遍历到(2,2)='1'                  │
    │  → DFS淹没 → count = 2                │
    │                                          │
    │  遍历到(3,3)='1'                      │
    │  → DFS淹没 → count = 3                │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n) 最坏情况
*/
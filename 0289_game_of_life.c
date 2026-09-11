/*
LeetCode 289. 生命游戏 (Game of Life)

题目描述：
根据 百度百科，生命游戏，简称为生命，是英国数学家约翰·何顿·康威在 1970 年发明的细胞自动机。
给定一个包含 m × n 个格子的面板，每个格子中的单元格可以是：
- 活着（1）或死了（0）
- 邻居是指其八个方向上相邻的单元格

规则：
1. 如果活细胞周围只有少于两个活邻居，则死亡（模拟人口不足）
2. 如果活细胞周围有两个或三个活邻居，则存活
3. 如果活细胞周围有超过三个活邻居，则死亡（模拟人口过剩）
4. 如果死细胞周围恰好有三个活邻居，则复活（模拟繁殖）

请原地更新面板。

示例：
输入: board = [[0,1,0],[0,0,1],[1,1,1],[0,0,0]]
输出: [[0,0,0],[1,0,1],[0,1,1],[0,1,0]]
*/
#include <stdio.h>
#include <stdlib.h>

void gameOfLife(int** board, int boardSize, int* boardColSize) {
    int m = boardSize, n = boardColSize[0];
    int dirs[8][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int live_neighbors = 0;
            for (int d = 0; d < 8; d++) {
                int ni = i + dirs[d][0], nj = j + dirs[d][1];
                if (ni >= 0 && ni < m && nj >= 0 && nj < n && abs(board[ni][nj]) == 1) {
                    live_neighbors++;
                }
            }

            if (board[i][j] == 1 && (live_neighbors < 2 || live_neighbors > 3)) {
                board[i][j] = -1;  /* 1 → 0 */
            }
            if (board[i][j] == 0 && live_neighbors == 3) {
                board[i][j] = 2;   /* 0 → 1 */
            }
        }
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == -1) board[i][j] = 0;
            else if (board[i][j] == 2) board[i][j] = 1;
        }
    }
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq_board(int **a, int m, int n, int expect[][3]) {
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] != expect[i][j]) return 0;
    return 1;
}

int main(void) {
    /* 测试1 */
    int r0[] = {0, 1, 0};
    int r1[] = {0, 0, 1};
    int r2[] = {1, 1, 1};
    int r3[] = {0, 0, 0};
    int *board1[] = {r0, r1, r2, r3};
    int cols1[] = {3, 3, 3, 3};
    int expect1[][3] = {{0, 0, 0}, {1, 0, 1}, {0, 1, 1}, {0, 1, 0}};
    gameOfLife(board1, 4, cols1);
    CHECK(eq_board(board1, 4, 3, expect1));
    printf("✓ 测试1通过\n");

    /* 测试2 */
    int b0[] = {1, 1};
    int b1[] = {1, 0};
    int *board2[] = {b0, b1};
    int cols2[] = {2, 2};
    int expect2[][3] = {{1, 1}, {1, 1}};
    gameOfLife(board2, 2, cols2);
    CHECK(eq_board(board2, 2, 2, expect2));
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
使用额外状态标记。1→0 用 -1 表示，0→1 用 2 表示。
这样可以同时读取旧状态和写入新状态。

图示：

    board = [[0, 1, 0],
             [0, 0, 1],
             [1, 1, 1],
             [0, 0, 0]]

    状态编码：
    - 0: 原来是0，现在还是0 (死→死)
    - 1: 原来是1，现在还是1 (活→活)
    - -1: 原来是1，现在变成0 (活→死)
    - 2: 原来是0，现在变成1 (死→活)

    以 (2,1) 为例：
    ┌─────────────────────────┐
    │  周围邻居：             │
    │  (1,0)=0 (1,1)=0 (1,2)=1│
    │  (2,0)=1       (2,2)=1 │
    │  (3,0)=0 (3,1)=0 (3,2)=0│
    │                         │
    │  活邻居数 = 3           │
    │  当前是1，2<=3<=3       │
    │  结果：存活             │
    └─────────────────────────┘

    为什么不用额外空间？
    - 直接修改原数组，但保留旧状态信息
    - 用正负数区分新旧状态

时间复杂度：O(m × n)
空间复杂度：O(1)
*/
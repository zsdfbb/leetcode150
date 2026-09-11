/*
LeetCode 130. 被围绕的区域 (Surrounded Regions)

题目描述：
给你一个 m x n 的矩阵 board，由字符 'X' 和 'O' 组成。
找到所有被 'X' 围绕的区域，并将这些区域里所有的 'O' 用 'X' 填充。

示例：
输入：board = [["X","X","X","X"],["X","O","O","X"],["X","X","O","X"],["X","O","X","X"]]
输出：[["X","X","X","X"],["X","X","X","X"],["X","X","X","X"],["X","O","X","X"]]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 从边界 (r0, c0) 出发 BFS，把所有连通的 'O' 标记为 'E'（未包围） */
static void bfs(char **board, int rows, int cols, int r0, int c0,
                int *qr, int *qc, int *head, int *tail) {
    qr[*tail] = r0;
    qc[*tail] = c0;
    (*tail)++;
    board[r0][c0] = 'E';

    static const int dr[4] = {0, 0, 1, -1};
    static const int dc[4] = {1, -1, 0, 0};

    while (*head < *tail) {
        int r = qr[*head], c = qc[*head];
        (*head)++;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && board[nr][nc] == 'O') {
                board[nr][nc] = 'E';
                qr[*tail] = nr;
                qc[*tail] = nc;
                (*tail)++;
            }
        }
    }
}

void solve(char** board, int boardSize, int* boardColSize) {
    if (!board || boardSize == 0 || boardColSize[0] == 0) return;
    int rows = boardSize, cols = boardColSize[0];

    int *qr = malloc((size_t)(rows * cols) * sizeof(int));
    int *qc = malloc((size_t)(rows * cols) * sizeof(int));
    int head = 0, tail = 0;

    for (int i = 0; i < rows; i++) {
        if (board[i][0] == 'O') bfs(board, rows, cols, i, 0, qr, qc, &head, &tail);
        if (board[i][cols - 1] == 'O') bfs(board, rows, cols, i, cols - 1, qr, qc, &head, &tail);
    }
    for (int j = 0; j < cols; j++) {
        if (board[0][j] == 'O') bfs(board, rows, cols, 0, j, qr, qc, &head, &tail);
        if (board[rows - 1][j] == 'O') bfs(board, rows, cols, rows - 1, j, qr, qc, &head, &tail);
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (board[i][j] == 'O') board[i][j] = 'X';
            else if (board[i][j] == 'E') board[i][j] = 'O';
        }
    }

    free(qr);
    free(qc);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 用可修改的字符数组构造 board */
    char r0[] = "XXXX";
    char r1[] = "XOOX";
    char r2[] = "XXOX";
    char r3[] = "XOXX";
    char *board[4] = {r0, r1, r2, r3};
    int cols[4] = {4, 4, 4, 4};

    solve(board, 4, cols);

    CHECK(strcmp(board[0], "XXXX") == 0);
    CHECK(strcmp(board[1], "XXXX") == 0);
    CHECK(strcmp(board[2], "XXXX") == 0);
    CHECK(strcmp(board[3], "XOXX") == 0);
    printf("✓ 测试1通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

从边界开始 BFS，将未被围绕的 'O' 标记为 'E'，最后 'O' 变 'X'，'E' 变 'O'。

核心思想：
直接找被包围的区域较麻烦。反向思考：与边界相连的 'O' 一定不会被 'X' 包围，
因此只需从四条边界上所有 'O' 出发做 BFS，把能到达的 'O' 全部标记为 'E'（保留）。
剩下的 'O' 就是被完全包围的，全部填成 'X'。

图示：

    board 初始:         处理边界 BFS 后:       结果:
    X X X X            X X X X               X X X X
    X O O X            X E E X               X X X X
    X X O X            X X E X               X X X X
    X O X X            X E X X               X O X X
                        ↑ 从边界 O 出发
                        标记到的都保留

    ┌─────────────────────────────────────────┐
    │  第1步: 从边界 'O' 出发 BFS 标记 'E'   │
    │  第2步: 'O' → 'X'（被包围）            │
    │          'E' → 'O'（还原，未被包围）    │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(m × n)（BFS 队列）
*/
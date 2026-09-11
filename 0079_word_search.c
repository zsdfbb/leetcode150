/*
LeetCode 79. 单词搜索 (Word Search)

题目描述：
给定一个 m x n 二维字符网格 board 和一个字符串 word。
如果 word 存在于网格中，返回 true；否则返回 false。

示例：
输入：board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCCED"
输出：true
*/
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static bool dfs(char **board, int rows, int cols, int r, int c, char *word, int idx) {
    if (word[idx] == '\0') return true;
    if (r < 0 || r >= rows || c < 0 || c >= cols || board[r][c] != word[idx]) return false;

    char temp = board[r][c];
    board[r][c] = '#';   /* 标记已访问 */
    bool found = dfs(board, rows, cols, r + 1, c, word, idx + 1) ||
                 dfs(board, rows, cols, r - 1, c, word, idx + 1) ||
                 dfs(board, rows, cols, r, c + 1, word, idx + 1) ||
                 dfs(board, rows, cols, r, c - 1, word, idx + 1);
    board[r][c] = temp;  /* 回溯恢复 */
    return found;
}

bool exist(char** board, int boardSize, int* boardColSize, char* word) {
    int rows = boardSize, cols = boardColSize[0];
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (dfs(board, rows, cols, i, j, word, 0))
                return true;
    return false;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int colSize[1] = {4};

    char b1[3][5] = {"ABCE", "SFCS", "ADEE"};
    char *rows1[3] = {b1[0], b1[1], b1[2]};
    CHECK(exist(rows1, 3, colSize, "ABCCED") == true);
    printf("✓ 测试1通过\n");

    char b2[3][5] = {"ABCE", "SFCS", "ADEE"};
    char *rows2[3] = {b2[0], b2[1], b2[2]};
    CHECK(exist(rows2, 3, colSize, "SEE") == true);
    printf("✓ 测试2通过\n");

    char b3[3][5] = {"ABCE", "SFCS", "ADEE"};
    char *rows3[3] = {b3[0], b3[1], b3[2]};
    CHECK(exist(rows3, 3, colSize, "ABCB") == false);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

DFS+回溯，标记已访问单元格，尝试四个方向。

这道题在网格上做深度优先搜索：
1. 枚举每个单元格作为起点；
2. 从起点向上下左右四个方向递归匹配 word 的下一个字符；
3. 访问过的单元格临时标记为 '#'，递归返回后恢复（回溯）。

时间复杂度：O(m × n × 3^L)，L 为 word 长度（四个方向中有一个是回头路）
空间复杂度：O(L)，递归栈深度
*/
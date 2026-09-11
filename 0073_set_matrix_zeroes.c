/*
LeetCode 73. 矩阵置零 (Set Matrix Zeroes)

题目描述：
给定一个 m x n 的矩阵，如果一个元素为 0，则将其所在行和列的所有元素都设为 0。请使用原地算法。

示例：
输入：matrix = [[1,1,1],[1,0,1],[1,1,1]]
输出：[[1,0,1],[0,0,0],[1,0,1]]
*/
#include <stdio.h>

void setZeroes(int** matrix, int matrixSize, int* matrixColSize) {
    int rows = matrixSize, cols = matrixColSize[0];
    int first_row_zero = 0, first_col_zero = 0;

    for (int i = 0; i < rows; i++)
        if (matrix[i][0] == 0) first_col_zero = 1;
    for (int j = 0; j < cols; j++)
        if (matrix[0][j] == 0) first_row_zero = 1;

    for (int i = 1; i < rows; i++)
        for (int j = 1; j < cols; j++)
            if (matrix[i][j] == 0) {
                matrix[i][0] = 0;
                matrix[0][j] = 0;
            }

    for (int i = 1; i < rows; i++)
        for (int j = 1; j < cols; j++)
            if (matrix[i][0] == 0 || matrix[0][j] == 0)
                matrix[i][j] = 0;

    if (first_row_zero)
        for (int j = 0; j < cols; j++) matrix[0][j] = 0;
    if (first_col_zero)
        for (int i = 0; i < rows; i++) matrix[i][0] = 0;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq_mat(int **m, int rows, int cols, const int *e) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (m[i][j] != e[i * cols + j]) return 0;
    return 1;
}

int main(void) {
    int colSize[1] = {3};
    int g1[3][3] = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    int *r1[3] = {g1[0], g1[1], g1[2]};
    int e1[3][3] = {{1, 0, 1}, {0, 0, 0}, {1, 0, 1}};
    setZeroes(r1, 3, colSize);
    CHECK(eq_mat(r1, 3, 3, (const int*)e1));
    printf("✓ 测试1通过\n");

    int g2[3][4] = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    int *r2[3] = {g2[0], g2[1], g2[2]};
    int colSize2[1] = {4};
    int e2[3][4] = {{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}};
    setZeroes(r2, 3, colSize2);
    CHECK(eq_mat(r2, 3, 4, (const int*)e2));
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
用第一行和第一列作为标记，记录哪些行和列需要置零。

图示：

    matrix = [[1, 1, 1],
              [1, 0, 1],
              [1, 1, 1]]

    ┌─────────────────────────────────────────┐
    │  第1步: 检查第一行/列是否有0          │
    │  第一行: 无0, first_row_zero=False     │
    │  第一列: 无0, first_col_zero=False     │
    │                                          │
    │  第2步: 用第一行/列标记                │
    │  matrix[1][1]=0 → 标记行1列1          │
    │  matrix[1][0]=0, matrix[0][1]=0        │
    │                                          │
    │  第3步: 根据标记置零                   │
    │  matrix[1][1]=0 (原位置)              │
    │  matrix[1][0]=0, matrix[0][1]=0        │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(1)
*/
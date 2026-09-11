/*
LeetCode 48. 旋转图像 (Rotate Image)

题目描述：
给定一个 n × n 的二维矩阵 matrix 表示一个图像。请你将图像顺时针旋转 90 度。
你必须在 原地 旋转图像，不能使用另一个矩阵。

示例：
输入：matrix = [[1,2,3],[4,5,6],[7,8,9]]
输出：[[7,4,1],[8,5,2],[9,6,3]]
*/
#include <stdio.h>
#include <stdlib.h>

void rotate(int** matrix, int matrixSize, int* matrixColSize) {
    (void)matrixColSize;
    int n = matrixSize;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int t = matrix[i][j];
            matrix[i][j] = matrix[j][i];
            matrix[j][i] = t;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0, k = n - 1; j < k; j++, k--) {
            int t = matrix[i][j];
            matrix[i][j] = matrix[i][k];
            matrix[i][k] = t;
        }
    }
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1 */
    int r0[] = {1, 2, 3};
    int r1[] = {4, 5, 6};
    int r2[] = {7, 8, 9};
    int *m1[3] = {r0, r1, r2};
    rotate(m1, 3, NULL);
    CHECK(m1[0][0] == 7 && m1[0][1] == 4 && m1[0][2] == 1);
    CHECK(m1[1][0] == 8 && m1[1][1] == 5 && m1[1][2] == 2);
    CHECK(m1[2][0] == 9 && m1[2][1] == 6 && m1[2][2] == 3);
    printf("✓ 测试1通过\n");

    /* 测试2 */
    int a0[] = {5, 1, 9, 11};
    int a1[] = {2, 4, 8, 10};
    int a2[] = {13, 3, 6, 7};
    int a3[] = {15, 14, 12, 16};
    int *m2[4] = {a0, a1, a2, a3};
    rotate(m2, 4, NULL);
    int exp[4][4] = {{15, 13, 2, 5}, {14, 3, 4, 1}, {12, 6, 8, 9}, {16, 7, 10, 11}};
    int ok = 1;
    for (int i = 0; i < 4 && ok; i++)
        for (int j = 0; j < 4 && ok; j++)
            if (m2[i][j] != exp[i][j]) ok = 0;
    CHECK(ok);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
先沿对角线转置，再水平翻转每一行。

图示：

    原始:                转置:               翻转:
    1 2 3              1 4 7              7 4 1
    4 5 6              2 5 8              8 5 2
    7 8 9              3 6 9              9 6 3

    ┌─────────────────────────────────────────┐
    │  第1步: 沿对角线转置 (i,j)↔(j,i)      │
    │  matrix[i][j], matrix[j][i] =         │
    │      matrix[j][i], matrix[i][j]        │
    │                                          │
    │  第2步: 每行翻转                        │
    │  row.reverse()                          │
    └─────────────────────────────────────────┘

时间复杂度：O(n²)
空间复杂度：O(1)
*/
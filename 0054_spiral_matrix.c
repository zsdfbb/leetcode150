/*
LeetCode 54. 螺旋矩阵 (Spiral Matrix)

题目描述：
给你一个 m 行 n 列的矩阵 matrix，请按照顺时针螺旋顺序，返回矩阵中的所有元素。

示例：
输入：matrix = [[1,2,3],[4,5,6],[7,8,9]]
输出：[1,2,3,6,9,8,7,4,5]
*/
#include <stdio.h>
#include <stdlib.h>

int* spiralOrder(int** matrix, int matrixSize, int* matrixColSize, int* returnSize) {
    if (matrixSize == 0) {
        *returnSize = 0;
        return NULL;
    }

    int rows = matrixSize;
    int cols = matrixColSize[0];
    int *res = malloc(sizeof(int) * (size_t)rows * (size_t)cols);
    int idx = 0;

    int top = 0, bottom = rows - 1;
    int left = 0, right = cols - 1;

    while (top <= bottom && left <= right) {
        for (int i = left; i <= right; i++) res[idx++] = matrix[top][i];
        top++;

        for (int i = top; i <= bottom; i++) res[idx++] = matrix[i][right];
        right--;

        if (top <= bottom) {
            for (int i = right; i >= left; i--) res[idx++] = matrix[bottom][i];
            bottom--;
        }

        if (left <= right) {
            for (int i = bottom; i >= top; i--) res[idx++] = matrix[i][left];
            left++;
        }
    }

    *returnSize = idx;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int *r = NULL;
    int sz = 0;

    /* 测试1 */
    int r0[] = {1, 2, 3};
    int r1[] = {4, 5, 6};
    int r2[] = {7, 8, 9};
    int *m1[3] = {r0, r1, r2};
    int col1[3] = {3, 3, 3};
    r = spiralOrder(m1, 3, col1, &sz);
    CHECK(sz == 9 && eq(r, (int[]){1, 2, 3, 6, 9, 8, 7, 4, 5}, 9));
    free(r);
    printf("✓ 测试1通过\n");

    /* 测试2 */
    int a0[] = {1, 2, 3, 4};
    int a1[] = {5, 6, 7, 8};
    int a2[] = {9, 10, 11, 12};
    int *m2[3] = {a0, a1, a2};
    int col2[3] = {4, 4, 4};
    r = spiralOrder(m2, 3, col2, &sz);
    int exp2[] = {1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7};
    CHECK(sz == 12 && eq(r, exp2, 12));
    free(r);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
模拟螺旋路径，维护上下左右四个边界。

图示：

    matrix = [[1, 2, 3],
              [4, 5, 6],
              [7, 8, 9]]

    ┌─────────────────────────────────────────┐
    │  路径:                                  │
    │  → 1, 2, 3                             │
    │  ↓ 6, 9                                │
    │  ← 8, 7                                │
    │  ↑ 4                                   │
    │  → 5                                   │
    │                                          │
    │  边界变化:                              │
    │  top=0→1, bottom=2→1                  │
    │  left=0→1, right=2→1                  │
    └─────────────────────────────────────────┘

时间复杂度：O(m × n)
空间复杂度：O(1) 不计输出
*/
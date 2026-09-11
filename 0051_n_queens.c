/*
LeetCode 51. N 皇后 (N-Queens)

题目描述：
按照国际象棋的规则，皇后可以攻击与之处在同一行或同一列或同一斜线上的棋子。
n 皇后问题研究的是如何将 n 个皇后放置在 n×n 的棋盘上，并且使皇后彼此之间不能相互攻击。
给定一个整数 n，返回所有不同的解决方案。

示例：
输入：n = 4
输出：[[".Q..","...Q","Q...","..Q."],["..Q.","Q...","...Q",".Q.."]]

说明：
LeetCode 原题的 C 签名是 char***（每个解是 n 行字符串棋盘，带 returnColumnSizes）。
本实现按约定降级为自测结构：返回 int**，其中每个解是长度为 n 的数组，
第 r 个元素表示第 r 行皇后的列号，与原始方案一一对应。
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int **boards; /* boards[i] = 解 i: n 个列号(每行皇后所在列) */
    int size;
    int cap;
    int n;
} NQ;

static void backtrack(NQ *ctx, int row, int *cols, int *col_used, int *diag1, int *diag2) {
    int n = ctx->n;
    if (row == n) {
        if (ctx->size == ctx->cap) {
            ctx->cap *= 2;
            ctx->boards = realloc(ctx->boards, sizeof(int*) * (size_t)ctx->cap);
        }
        int *sol = malloc(sizeof(int) * (size_t)n);
        for (int i = 0; i < n; i++) sol[i] = cols[i];
        ctx->boards[ctx->size++] = sol;
        return;
    }

    for (int c = 0; c < n; c++) {
        int d1 = row + n - 1 - c; /* 主对角线 r - c 加上偏移量 */
        int d2 = row + c;         /* 副对角线 r + c */
        if (col_used[c] || diag1[d1] || diag2[d2]) continue;

        cols[row] = c;
        col_used[c] = 1;
        diag1[d1] = 1;
        diag2[d2] = 1;
        backtrack(ctx, row + 1, cols, col_used, diag1, diag2);
        col_used[c] = 0;
        diag1[d1] = 0;
        diag2[d2] = 0;
    }
}

/* 返回 int**, 每行对应一个解(长度为 n 的数组, 每行皇后的列号) */
int** solveNQueens(int n, int* returnSize, int** returnColumnSizes) {
    NQ ctx;
    ctx.cap = 8;
    ctx.size = 0;
    ctx.n = n;
    ctx.boards = malloc(sizeof(int*) * (size_t)ctx.cap);

    int *cols = malloc(sizeof(int) * (size_t)n);
    int *col_used = calloc((size_t)n, sizeof(int));
    int *diag1 = calloc((size_t)(2 * n - 1), sizeof(int));
    int *diag2 = calloc((size_t)(2 * n - 1), sizeof(int));

    backtrack(&ctx, 0, cols, col_used, diag1, diag2);

    free(cols);
    free(col_used);
    free(diag1);
    free(diag2);

    *returnSize = ctx.size;
    int *cc = malloc(sizeof(int) * (size_t)ctx.size);
    for (int i = 0; i < ctx.size; i++) cc[i] = n;
    *returnColumnSizes = cc;
    return ctx.boards;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

/* 校验某个解是否合法: 列号互不相同且不在同一对角线 */
static int is_valid(int *cols, int n) {
    for (int r = 0; r < n; r++) {
        if (cols[r] < 0 || cols[r] >= n) return 0;
        for (int r2 = 0; r2 < r; r2++) {
            if (cols[r2] == cols[r]) return 0;                       /* 同列 */
            if (r2 - cols[r2] == r - cols[r]) return 0;              /* 主对角线 */
            if (r2 + cols[r2] == r + cols[r]) return 0;              /* 副对角线 */
        }
    }
    return 1;
}

int main(void) {
    int size = 0;
    int *cols = NULL;

    int **r = solveNQueens(4, &size, &cols);
    CHECK(size == 2);
    for (int i = 0; i < size; i++) CHECK(is_valid(r[i], 4));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试1通过: n=4, 2种解\n");

    r = solveNQueens(1, &size, &cols);
    CHECK(size == 1);
    CHECK(cols[0] == 1 && is_valid(r[0], 1));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试2通过: n=1, 1种解\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

回溯法，用集合记录已占用的列和对角线。
（C 实现中：col_used 记列、diag1 记主对角线 r - c、diag2 记副对角线 r + c，
每行只放一个皇后，直接按行推进。）

时间复杂度：O(n!) — 上界，因剪枝实际更小
空间复杂度：O(n) — 递归栈 + 三个标记数组
*/
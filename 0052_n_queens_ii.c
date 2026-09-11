/*
LeetCode 52. N皇后 II (N-Queens II)

题目描述：
n 皇后问题研究的是如何将 n 个皇后放置在 n×n 的棋盘上，并且使皇后彼此之间不能相互攻击。
给你一个整数 n ，返回 n 皇后问题不同解决方案的数量。

示例：
输入：n = 4
输出：2
解释：存在两种不同的解法。

输入：n = 1
输出：1
*/
#include <stdio.h>
#include <stdlib.h>

static void backtrack(int n, int row, int *col_used, int *diag1, int *diag2, int *count) {
    if (row == n) {
        (*count)++;
        return;
    }

    for (int c = 0; c < n; c++) {
        int d1 = row + n - 1 - c; /* 主对角线 r - c 加偏移 */
        int d2 = row + c;         /* 副对角线 r + c */
        if (col_used[c] || diag1[d1] || diag2[d2]) continue;

        col_used[c] = 1;
        diag1[d1] = 1;
        diag2[d2] = 1;
        backtrack(n, row + 1, col_used, diag1, diag2, count);
        col_used[c] = 0;
        diag1[d1] = 0;
        diag2[d2] = 0;
    }
}

int totalNQueens(int n) {
    int *col_used = calloc((size_t)n, sizeof(int));
    int *diag1 = calloc((size_t)(2 * n - 1), sizeof(int));
    int *diag2 = calloc((size_t)(2 * n - 1), sizeof(int));
    int count = 0;

    backtrack(n, 0, col_used, diag1, diag2, &count);

    free(col_used);
    free(diag1);
    free(diag2);
    return count;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    CHECK(totalNQueens(1) == 1);
    printf("✓ 测试1通过: n=1, 1种解\n");

    CHECK(totalNQueens(4) == 2);
    printf("✓ 测试2通过: n=4, 2种解\n");

    CHECK(totalNQueens(5) == 10);
    printf("✓ 测试3通过: n=5, 10种解\n");

    CHECK(totalNQueens(8) == 92);
    printf("✓ 测试4通过: n=8, 92种解\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
逐行放置皇后。每一行尝试每一列，若当前位置与已放置的皇后不冲突（不同列、不同主对角线、不同副对角线），则放置并递归到下一行。
不需要显式棋盘；只用三个集合追踪已占用位置，到第 n 行收集一个解。

图示：

    n = 4 的两种解法：

    解法1:                解法2:
    ┌───┬───┬───┬───┐   ┌───┬───┬───┬───┐
    │   │   │ Q │   │   │ Q │   │   │   │
    ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
    │ Q │   │   │   │   │   │   │   │ Q │
    ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
    │   │   │   │ Q │   │   │   │ Q │   │
    ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
    │   │ Q │   │   │   │   │ Q │   │   │
    └───┴───┴───┴───┘   └───┴───┴───┴───┘

    三种冲突示意（已放置皇后 Q）：

    ┌──────────────────────────────────────┐
    │       列冲突:  (r, c) 同列 → c 相等 │
    │                                      │
    │       主对角线: r - c 相等           │
    │         Q . . .                      │
    │         . Q . .     ← r-c 都是 0    │
    │         . . Q .                      │
    │                                      │
    │       副对角线: r + c 相等           │
    │         . . . Q                      │
    │         . . Q .     ← r+c 都是 3    │
    │         . Q . .                      │
    └──────────────────────────────────────┘

    回溯过程（n=4）:
    ┌──────────────────────────────────────┐
    │  row=0: 尝试 col=0                   │
    │   row=1: 尝试 col=2                  │
    │    row=2: 尝试 col=... (冲突，回溯)   │
    │   ...                                │
    │  到达 row=4 时计数 +1               │
    └──────────────────────────────────────┘

时间复杂度：O(n!) — 上界，因剪枝实际更小
空间复杂度：O(n) — 递归栈 + 三个集合
*/
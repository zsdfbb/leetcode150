/*
LeetCode 77. 组合 (Combinations)

题目描述：
给定两个整数 n 和 k，返回范围 [1, n] 中所有可能的 k 个数的组合。
你可以按任何顺序返回答案。

示例：
输入：n = 4, k = 2
输出：[[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]

输入：n = 1, k = 1
输出：[[1]]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 回溯状态 */
static int **res;
static int *cols;
static int size, cap;
static int *path;
static int g_n, g_k;

static void backtrack(int start, int len) {
    if (len == g_k) {
        if (size == cap) {
            cap *= 2;
            res = realloc(res, (size_t)cap * sizeof(int*));
            cols = realloc(cols, (size_t)cap * sizeof(int));
        }
        int *comb = malloc((size_t)g_k * sizeof(int));
        memcpy(comb, path, (size_t)g_k * sizeof(int));
        res[size] = comb;
        cols[size] = g_k;
        size++;
        return;
    }
    /* 剪枝：剩余可选元素 (n - start + 1) < 还需要 (k - len) 直接返回 */
    if (g_n - start + 1 < g_k - len) return;
    for (int i = start; i <= g_n; i++) {
        path[len] = i;
        backtrack(i + 1, len + 1);
    }
}

int** combine(int n, int k, int* returnSize, int** returnColumnSizes) {
    size = 0;
    cap = 8;
    g_n = n;
    g_k = k;
    res = malloc((size_t)cap * sizeof(int*));
    cols = malloc((size_t)cap * sizeof(int));
    path = malloc((size_t)k * sizeof(int));

    backtrack(1, 0);

    free(path);
    *returnSize = size;
    *returnColumnSizes = cols;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int has_comb(int **r, int rsize, int *vals, int k) {
    for (int i = 0; i < rsize; i++) {
        int ok = 1;
        for (int j = 0; j < k; j++)
            if (r[i][j] != vals[j]) { ok = 0; break; }
        if (ok) return 1;
    }
    return 0;
}

int main(void) {
    int size;
    int *cols;

    int expected1[][2] = {{1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4}};
    int **r = combine(4, 2, &size, &cols);
    CHECK(size == 6);
    for (int i = 0; i < 6; i++) CHECK(has_comb(r, size, expected1[i], 2));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试1通过: n=4, k=2 共6组\n");

    r = combine(1, 1, &size, &cols);
    CHECK(size == 1 && cols[0] == 1 && r[0][0] == 1);
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试2通过: n=1, k=1\n");

    r = combine(5, 3, &size, &cols);
    CHECK(size == 10); /* C(5,3) = 10 */
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试3通过: n=5, k=3 共10组\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
回溯。维护一个递增路径 path，从 start 开始枚举数字加入 path，再递归到 i+1。
当 path 长度达到 k 时收集一份答案。

剪枝：
若剩余可选数 (n - start + 1) 不足以填满 path 到 k 个，提早返回，避免无谓递归。

图示：

    n = 4, k = 2

    回溯树：

              ┌── [1] ──┬── [1,2] ★
              │        ├── [1,3] ★
              │        └── [1,4] ★
    start=1 ──┤
              ├── [2] ──┬── [2,3] ★
              │        └── [2,4] ★
              └── [3] ──└── [3,4] ★

    ★ 表示 len(path)==k，收集答案

    剪枝示意 (n=5, k=3, 当前 path=[4], start=4):
    ┌──────────────────────────────────────┐
    │  path 长度 = 1, 还需 k - len = 2   │
    │  剩余可选 = n - start + 1 = 2       │
    │  2 < 2 ? 否, 仍尝试                │
    │                                      │
    │  若 start=5: 剩余=1, 1 < 2 → 剪枝  │
    └──────────────────────────────────────┘

时间复杂度：O(C(n, k) × k) — 组合数 × 每组长度
空间复杂度：O(k) — 递归栈 + 单条 path（不计输出）
*/
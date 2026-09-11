/*
LeetCode 39. 组合总和 (Combination Sum)

题目描述：
给你一个无重复元素的数组 candidates 和一个目标数 target，找出可以使数组中数字和为 target 的所有组合。
同一个数字可以无限制重复被选取。

示例：
输入：candidates = [2,3,6,7], target = 7
输出：[[2,2,3],[7]]
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int **res;
    int *cols;
    int size;
    int cap;
} Ctx;

static void backtrack(int *cand, int n, int target, int start, int *path, int plen, Ctx *ctx) {
    if (target == 0) {
        if (ctx->size == ctx->cap) {
            ctx->cap *= 2;
            ctx->res = realloc(ctx->res, sizeof(int*) * (size_t)ctx->cap);
            ctx->cols = realloc(ctx->cols, sizeof(int) * (size_t)ctx->cap);
        }
        int *sol = malloc(sizeof(int) * (size_t)plen);
        for (int i = 0; i < plen; i++) sol[i] = path[i];
        ctx->res[ctx->size] = sol;
        ctx->cols[ctx->size] = plen;
        ctx->size++;
        return;
    }
    if (target < 0) return;

    for (int i = start; i < n; i++) {
        path[plen] = cand[i];
        backtrack(cand, n, target - cand[i], i, path, plen + 1, ctx);
    }
}

int** combinationSum(int* candidates, int candidatesSize, int target, int* returnSize, int** returnColumnSizes) {
    Ctx ctx;
    ctx.cap = 16;
    ctx.size = 0;
    ctx.res = malloc(sizeof(int*) * (size_t)ctx.cap);
    ctx.cols = malloc(sizeof(int) * (size_t)ctx.cap);
    int *path = malloc(sizeof(int) * (size_t)(target + 1));

    backtrack(candidates, candidatesSize, target, 0, path, 0, &ctx);
    free(path);

    *returnSize = ctx.size;
    *returnColumnSizes = ctx.cols;
    return ctx.res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int cmp_int(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

/* 检查结果中是否包含 {exp[0..expn-1]} 这个组合(元素顺序无关,允许重复) */
static int has_comb(int **res, int *cols, int size, int *exp, int expn) {
    int buf[32];
    qsort(exp, (size_t)expn, sizeof(int), cmp_int);
    for (int i = 0; i < size; i++) {
        if (cols[i] != expn) continue;
        for (int j = 0; j < expn; j++) buf[j] = res[i][j];
        qsort(buf, (size_t)expn, sizeof(int), cmp_int);
        int ok = 1;
        for (int j = 0; j < expn; j++) {
            if (buf[j] != exp[j]) { ok = 0; break; }
        }
        if (ok) return 1;
    }
    return 0;
}

int main(void) {
    int c1[] = {2, 3, 6, 7};
    int *cols = NULL;
    int size = 0;
    int **r = combinationSum(c1, 4, 7, &size, &cols);
    int e1[] = {2, 2, 3};
    int e2[] = {7};
    CHECK(size == 2);
    CHECK(has_comb(r, cols, size, e1, 3) && has_comb(r, cols, size, e2, 1));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试1通过\n");

    int c2[] = {2, 3, 5};
    r = combinationSum(c2, 3, 8, &size, &cols);
    CHECK(size == 3);
    for (int i = 0; i < size; i++) free(r[i]);
    free(r);
    free(cols);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
回溯法。每个数字可以重复使用，所以递归时从当前位置开始。

图示：

    candidates = [2, 3, 6, 7], target = 7

    ┌─────────────────────────────────────────┐
    │  回溯树:                               │
    │                                          │
    │          []                             │
    │         / |  \  \                       │
    │       2   3   6   7  → 找到 [7]        │
    │      /    |                               │
    │    2,2   3,3                             │
    │    /     (6>7,跳过)                     │
    │  2,2,2                                   │
    │   (6<7,继续)                            │
    │  2,2,2,2 (8>7,回溯)                    │
    │  2,2,3 → 7 ✓ 找到 [2,2,3]             │
    └─────────────────────────────────────────┘

时间复杂度：O(target^(n/min(candidates)))
空间复杂度：O(target/min(candidates))
*/
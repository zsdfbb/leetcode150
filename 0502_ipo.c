/*
LeetCode 502. IPO (IPO)

题目描述：
假设你是一名企业家，有 n 个投资项目可选。每个项目都有一个利润和一个最低资本要求。
你最初有 w 资本。完成最多 k 个项目，返回最终可以获得的最大资本。

示例：
输入：k = 2, w = 0, profits = [1,2,3], capital = [0,1,1]
输出：4
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int capital;
    int profit;
} Project;

static int cmp_proj(const void *a, const void *b) {
    const Project *x = (const Project *)a;
    const Project *y = (const Project *)b;
    if (x->capital != y->capital)
        return (x->capital > y->capital) - (x->capital < y->capital);
    return (x->profit > y->profit) - (x->profit < y->profit);
}

/* 大顶堆: 每次取利润最大的项目 */
static void heap_push(int *h, int *n, int v) {
    int i = (*n)++;
    h[i] = v;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] >= h[i]) break;
        int t = h[p];
        h[p] = h[i];
        h[i] = t;
        i = p;
    }
}

static int heap_pop(int *h, int *n) {
    int top = h[0];
    h[0] = h[--(*n)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < *n && h[l] > h[m]) m = l;
        if (r < *n && h[r] > h[m]) m = r;
        if (m == i) break;
        int t = h[m];
        h[m] = h[i];
        h[i] = t;
        i = m;
    }
    return top;
}

int findMaximizedCapital(int k, int w, int *profits, int profitsSize, int *capital, int capitalSize) {
    (void)capitalSize;
    int n = profitsSize;
    Project *projects = malloc((size_t)(n > 0 ? n : 1) * sizeof(Project));
    for (int i = 0; i < n; i++) {
        projects[i].capital = capital[i];
        projects[i].profit = profits[i];
    }
    qsort(projects, (size_t)n, sizeof(Project), cmp_proj);

    int *heap = malloc((size_t)(n > 0 ? n : 1) * sizeof(int));
    int hn = 0, idx = 0;
    long long W = w;

    for (int round = 0; round < k; round++) {
        while (idx < n && (long long)projects[idx].capital <= W) {
            heap_push(heap, &hn, projects[idx].profit);
            idx++;
        }
        if (hn == 0) break;
        W += heap_pop(heap, &hn);
    }

    free(heap);
    free(projects);
    return (int)W;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    {
        int profits[] = {1, 2, 3};
        int capital[] = {0, 1, 1};
        CHECK(findMaximizedCapital(2, 0, profits, 3, capital, 3) == 4);
        printf("✓ 测试1通过\n");
    }
    {
        int profits[] = {1, 2, 3};
        int capital[] = {0, 1, 2};
        CHECK(findMaximizedCapital(3, 0, profits, 3, capital, 3) == 6);
        printf("✓ 测试2通过\n");
    }

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
贪心+堆。每次选择当前资本能做的利润最大的项目。

图示：

    k=2, w=0, profits=[1,2,3], capital=[0,1,1]

    ┌─────────────────────────────────────────┐
    │  排序后：[(0,1), (1,2), (1,3)]         │
    │                                          │
    │  第1轮 (k=2):                           │
    │  w=0，能做 capital<=0 的项目            │
    │  可选：项目1 (利润1)                    │
    │  堆：[-1]                               │
    │  弹出 -1 → w = 0+1 = 1                 │
    │                                          │
    │  第2轮 (k=1):                           │
    │  w=1，能做 capital<=1 的项目            │
    │  可选：项目2 (利润2), 项目3 (利润3)    │
    │  堆：[-3, -2]                           │
    │  弹出 -3 → w = 1+3 = 4                 │
    │                                          │
    │  结果 = 4                               │
    └─────────────────────────────────────────┘

时间复杂度：O(n log n)
空间复杂度：O(n)
*/
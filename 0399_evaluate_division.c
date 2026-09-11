/*
LeetCode 399. 除法求值 (Evaluate Division)

题目描述：
给你一个变量对数组 equations，每个变量对中，两个变量分别用字母表示。
再给你一个数值数组 values，其中 values[i] 表示 equations[i][0] 与 equations[i][1] 的比值。
最后给你一些问题 queries，根据已知信息返回结果。

示例：
输入：equations = [["a","b"],["b","c"]], values = [2.0,3.0],
     queries = [["a","c"],["b","a"],["a","e"],["a","a"],["x","x"]]
输出：[6.00000,0.50000,-1.00000,1.00000,-1.00000]
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 64     /* 最大变量数 */
#define MAXE 256    /* 每个变量的最大邻接数 */

typedef struct {
    int to;
    double w;
} Edge;

typedef struct {
    const char *vars[MAXV];
    int nvars;
    Edge adj[MAXV][MAXE];
    int deg[MAXV];
} Graph;

/* 注册变量并返回下标（重复则返回已有下标） */
static int var_id(Graph *g, const char *name) {
    for (int i = 0; i < g->nvars; i++)
        if (strcmp(g->vars[i], name) == 0) return i;
    g->vars[g->nvars] = name;
    return g->nvars++;
}

/* 只查询，不新增：不存在返回 -1 */
static int find_var(Graph *g, const char *name) {
    for (int i = 0; i < g->nvars; i++)
        if (strcmp(g->vars[i], name) == 0) return i;
    return -1;
}

static double bfs(Graph *g, int start, int end) {
    if (start == end) return 1.0;
    double dist[MAXV];
    int visited[MAXV] = {0};
    int queue[MAXV];
    int qh = 0, qt = 0;

    visited[start] = 1;
    dist[start] = 1.0;
    queue[qt++] = start;

    while (qh < qt) {
        int u = queue[qh++];
        if (u == end) return dist[u];
        for (int e = 0; e < g->deg[u]; e++) {
            int v = g->adj[u][e].to;
            if (!visited[v]) {
                visited[v] = 1;
                dist[v] = dist[u] * g->adj[u][e].w;
                queue[qt++] = v;
            }
        }
    }
    return -1.0;
}

/* equations[i] 是长度为 2 的字符串数组, values[i] 为 a/b 的比值 */
double* calcEquation(char*** equations, int equationsSize, double* values,
                     char*** queries, int queriesSize, int* returnSize) {
    Graph g;
    g.nvars = 0;
    for (int i = 0; i < MAXV; i++) g.deg[i] = 0;

    for (int i = 0; i < equationsSize; i++) {
        int a = var_id(&g, equations[i][0]);
        int b = var_id(&g, equations[i][1]);
        g.adj[a][g.deg[a]++] = (Edge){b, values[i]};
        g.adj[b][g.deg[b]++] = (Edge){a, 1.0 / values[i]};
    }

    double *res = malloc((size_t)queriesSize * sizeof(double));
    for (int i = 0; i < queriesSize; i++) {
        int a = find_var(&g, queries[i][0]);
        int b = find_var(&g, queries[i][1]);
        if (a < 0 || b < 0) {
            res[i] = -1.0;   /* 变量不在图中 */
        } else {
            res[i] = bfs(&g, a, b);
        }
    }
    *returnSize = queriesSize;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int close_enough(double a, double b) {
    double diff = a - b;
    if (diff < 0) diff = -diff;
    return diff < 1e-9;
}

int main(void) {
    char *e1[2] = {"a", "b"};
    char *e2[2] = {"b", "c"};
    char **eqs[2] = {e1, e2};
    double vals[2] = {2.0, 3.0};

    char *q1[2] = {"a", "c"};
    char *q2[2] = {"b", "a"};
    char *q3[2] = {"a", "e"};
    char *q4[2] = {"a", "a"};
    char *q5[2] = {"x", "x"};
    char **qs[5] = {q1, q2, q3, q4, q5};

    int size = 0;
    double *r = calcEquation(eqs, 2, vals, qs, 5, &size);
    CHECK(size == 5);
    CHECK(close_enough(r[0], 6.0));
    CHECK(close_enough(r[1], 0.5));
    CHECK(close_enough(r[2], -1.0));
    CHECK(close_enough(r[3], 1.0));
    CHECK(close_enough(r[4], -1.0));
    free(r);
    printf("✓ 测试通过!\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

建图后BFS求路径乘积。
*/
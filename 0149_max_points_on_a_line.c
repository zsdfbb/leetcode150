/*
LeetCode 149. 直线上最多的点数 (Max Points on a Line)

题目描述：
给你一个数组 points ，其中 points[i] = [xi, yi] 表示 X-Y 平面上的一个点。
求最多有多少个点位于同一条直线上。

示例：
输入：points = [[1,1],[2,2],[3,3]]
输出：3

输入：points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]
输出：4
*/
#include <stdio.h>
#include <stdlib.h>

/* ---- 斜率哈希表: 键是约分后的 (dy, dx) 整数对 ---- */
typedef struct {
    int dy;
    int dx;
    int count;
    int used;
} SlopeEntry;

typedef struct {
    SlopeEntry *e;
    int cap;
} SlopeMap;

static unsigned slope_hash(int dy, int dx, int cap) {
    unsigned h = (unsigned)dy * 31u + (unsigned)dx;
    return (h * 2654435761u) % (unsigned)cap;
}

static void smap_init(SlopeMap *m, int cap) {
    m->cap = cap;
    m->e = calloc((size_t)cap, sizeof(SlopeEntry));
}

static void smap_clear(SlopeMap *m) {
    for (int i = 0; i < m->cap; i++) m->e[i].used = 0;
}

static void smap_free(SlopeMap *m) {
    free(m->e);
}

static void smap_add(SlopeMap *m, int dy, int dx) {
    unsigned h = slope_hash(dy, dx, m->cap);
    while (m->e[h].used) {
        if (m->e[h].dy == dy && m->e[h].dx == dx) {
            m->e[h].count++;
            return;
        }
        h = (h + 1) % (unsigned)m->cap;
    }
    m->e[h].used = 1;
    m->e[h].dy = dy;
    m->e[h].dx = dx;
    m->e[h].count = 1;
}

static int smap_max(const SlopeMap *m) {
    int best = 0;
    for (int i = 0; i < m->cap; i++)
        if (m->e[i].used && m->e[i].count > best) best = m->e[i].count;
    return best;
}

/* ---- 斜率约分 ---- */
static int igcd(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static void reduce(int dy, int dx, int *r_dy, int *r_dx) {
    if (dx == 0) { *r_dy = 1; *r_dx = 0; return; } /* 垂直线 */
    if (dy == 0) { *r_dy = 0; *r_dx = 1; return; } /* 水平线 */
    int g = igcd(dy, dx);
    dy /= g;
    dx /= g;
    if (dx < 0) { dy = -dy; dx = -dx; } /* 统一符号 */
    *r_dy = dy;
    *r_dx = dx;
}

int maxPoints(int** points, int pointsSize, int* pointsColSize) {
    (void)pointsColSize;
    if (pointsSize <= 2) return pointsSize;

    int best = 0;
    SlopeMap m;
    smap_init(&m, pointsSize * 2 + 1);

    for (int i = 0; i < pointsSize; i++) {
        smap_clear(&m);
        int same = 1; /* 与 points[i] 重合的点 */
        for (int j = i + 1; j < pointsSize; j++) {
            int dy = points[j][1] - points[i][1];
            int dx = points[j][0] - points[i][0];
            if (dy == 0 && dx == 0) { same++; continue; }
            int ry, rx;
            reduce(dy, dx, &ry, &rx);
            smap_add(&m, ry, rx);
        }
        int local = smap_max(&m);
        if (local + same > best) best = local + same;
    }

    smap_free(&m);
    return best;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int cs[6];

    int p1[3][2] = {{1, 1}, {2, 2}, {3, 3}};
    int *pp1[3] = {p1[0], p1[1], p1[2]};
    CHECK(maxPoints(pp1, 3, cs) == 3);
    printf("✓ 测试1通过: 三点共线 = 3\n");

    int p2[6][2] = {{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}};
    int *pp2[6] = {p2[0], p2[1], p2[2], p2[3], p2[4], p2[5]};
    CHECK(maxPoints(pp2, 6, cs) == 4);
    printf("✓ 测试2通过: 官方用例 = 4\n");

    int p3[3][2] = {{0, 0}, {0, 0}, {0, 0}};
    int *pp3[3] = {p3[0], p3[1], p3[2]};
    CHECK(maxPoints(pp3, 3, cs) == 3);
    printf("✓ 测试3通过: 全部重合 = 3\n");

    int p4[4][2] = {{1, 1}, {1, 2}, {1, 3}, {2, 1}};
    int *pp4[4] = {p4[0], p4[1], p4[2], p4[3]};
    CHECK(maxPoints(pp4, 4, cs) == 3);
    printf("✓ 测试4通过: 垂直线 = 3\n");

    int p5[1][2] = {{0, 0}};
    int *pp5[1] = {p5[0]};
    CHECK(maxPoints(pp5, 1, cs) == 1);
    printf("✓ 测试5通过: 单点 = 1\n");

    CHECK(maxPoints(NULL, 0, NULL) == 0);
    printf("✓ 测试6通过: 空数组 = 0\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
枚举每个点 i 作为"基准点"，统计其他点与它连线的斜率，相同斜率的点一定共线。
斜率用约分后的 (dy, dx) 元组表示，避免浮点数精度问题。
最后答案 = max(某斜率计数 + 重合点数)。

斜率约分：
    ┌─────────────────────────────────────────┐
    │  dx = 0        → (1, 0)   垂直线       │
    │  dy = 0        → (0, 1)   水平线       │
    │  否则          → 约分后，dx<0 时取反    │
    └─────────────────────────────────────────┘

    用 gcd(dy, dx) 约分；dx < 0 时整体取反，确保 (1,1) 和 (-1,-1)
    映射到同一个键。

图示（官方用例）：

    ┌─────────────────────────────────────────────┐
    │  points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]
    │                                              │
    │  以 (1,1) 为基准，斜率统计：                │
    │    (3,2)-(1,1): (1,2)   → [3,2]              │
    │    (5,3)-(1,1): (2,4)=(1,2) → [5,3]          │
    │    (4,1)-(1,1): (0,3)=(0,1) → [4,1]          │
    │    (2,3)-(1,1): (2,1)   → [2,3]              │
    │    (1,4)-(1,1): (3,0)=(1,0) → [1,4]          │
    │                                              │
    │  相同斜率 (1,2) 出现 2 次：                  │
    │    [1,1], [3,2], [5,3] 共线 → 3 个点        │
    │  ...                                         │
    │  某基准点上某斜率出现 3 次 + 基准点 = 4      │
    └─────────────────────────────────────────────┘

时间复杂度：O(n^2)
空间复杂度：O(n) — 每轮的哈希表最多 O(n)
*/
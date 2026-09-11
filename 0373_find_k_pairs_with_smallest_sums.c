/*
LeetCode 373. 查找和最小的 K 对数字 (Find K Pairs with Smallest Sums)

题目描述：
给定两个以非递减顺序排列的整数数组 nums1 和 nums2，以及一个整数 k。
定义一对值 (u,v)，其中第一个元素来自 nums1，第二个元素来自 nums2。
请找到和最小的 k 个数对 (u1,v1), (u2,v2) ... (uk,vk)，按和的大小升序返回。

示例：
输入: nums1 = [1,7,11], nums2 = [2,4,6], k = 3
输出: [[1,2],[1,4],[1,6]]

输入: nums1 = [1,1,2], nums2 = [1,2,3], k = 2
输出: [[1,1],[1,1]]
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int sum;
    int i;
    int j;
} Pair;

typedef struct {
    Pair *data;
    int size;
    int cap;
} MinHeap;

static void hp_push(MinHeap *h, Pair p) {
    if (h->size == h->cap) {
        h->cap *= 2;
        h->data = realloc(h->data, (size_t)h->cap * sizeof(Pair));
    }
    int i = h->size++;
    h->data[i] = p;
    while (i > 0) {
        int par = (i - 1) / 2;
        if (h->data[par].sum <= h->data[i].sum) break;
        Pair t = h->data[par];
        h->data[par] = h->data[i];
        h->data[i] = t;
        i = par;
    }
}

static Pair hp_pop(MinHeap *h) {
    Pair top = h->data[0];
    h->data[0] = h->data[--h->size];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < h->size && h->data[l].sum < h->data[m].sum) m = l;
        if (r < h->size && h->data[r].sum < h->data[m].sum) m = r;
        if (m == i) break;
        Pair t = h->data[m];
        h->data[m] = h->data[i];
        h->data[i] = t;
        i = m;
    }
    return top;
}

int** kSmallestPairs(int* nums1, int nums1Size, int* nums2, int nums2Size,
                     int k, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    if (nums1Size == 0 || nums2Size == 0 || k == 0) {
        *returnColumnSizes = NULL;
        return NULL;
    }

    /* visited 防止同一格 (i,j) 重复入堆 */
    char *visited = calloc((size_t)nums1Size * nums2Size, 1);

    MinHeap h = {NULL, 0, 16};
    h.data = malloc((size_t)h.cap * sizeof(Pair));
    hp_push(&h, (Pair){nums1[0] + nums2[0], 0, 0});
    visited[0] = 1;

    int cap = k > 0 ? k : 1;
    int **res = malloc((size_t)cap * sizeof(int*));
    int *cols = malloc((size_t)cap * sizeof(int));
    int size = 0;

    while (h.size > 0 && size < k) {
        Pair p = hp_pop(&h);
        int *pr = malloc(2 * sizeof(int));
        pr[0] = nums1[p.i];
        pr[1] = nums2[p.j];
        res[size] = pr;
        cols[size] = 2;
        size++;

        if (p.j + 1 < nums2Size && !visited[(size_t)p.i * nums2Size + p.j + 1]) {
            hp_push(&h, (Pair){nums1[p.i] + nums2[p.j + 1], p.i, p.j + 1});
            visited[(size_t)p.i * nums2Size + p.j + 1] = 1;
        }
        if (p.i + 1 < nums1Size && !visited[(size_t)(p.i + 1) * nums2Size + p.j]) {
            hp_push(&h, (Pair){nums1[p.i + 1] + nums2[p.j], p.i + 1, p.j});
            visited[(size_t)(p.i + 1) * nums2Size + p.j] = 1;
        }
    }

    free(h.data);
    free(visited);
    *returnSize = size;
    *returnColumnSizes = cols;
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

static int pairs_eq(int **r, int size, int expect[][2], int n) {
    if (size != n) return 0;
    for (int t = 0; t < n; t++)
        if (r[t][0] != expect[t][0] || r[t][1] != expect[t][1]) return 0;
    return 1;
}

int main(void) {
    int size = 0;
    int *cols = NULL;
    int **r;

    int a1[] = {1, 7, 11};
    int b1[] = {2, 4, 6};
    int e1[][2] = {{1, 2}, {1, 4}, {1, 6}};
    r = kSmallestPairs(a1, 3, b1, 3, 3, &size, &cols);
    CHECK(pairs_eq(r, size, e1, 3));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r); free(cols);
    printf("✓ 测试1通过: [1,7,11]x[2,4,6] k=3\n");

    int a2[] = {1, 1, 2};
    int b2[] = {1, 2, 3};
    int e2[][2] = {{1, 1}, {1, 1}};
    r = kSmallestPairs(a2, 3, b2, 3, 2, &size, &cols);
    CHECK(pairs_eq(r, size, e2, 2));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r); free(cols);
    printf("✓ 测试2通过: [1,1,2]x[1,2,3] k=2\n");

    int a3[] = {1, 2};
    int b3[] = {3};
    int e3[][2] = {{1, 3}, {2, 3}};
    r = kSmallestPairs(a3, 2, b3, 1, 10, &size, &cols);
    CHECK(pairs_eq(r, size, e3, 2));
    for (int i = 0; i < size; i++) free(r[i]);
    free(r); free(cols);
    printf("✓ 测试3通过: k 超出范围\n");

    r = kSmallestPairs(a2, 3, b2, 3, 0, &size, &cols);
    CHECK(size == 0);
    free(r); free(cols);
    printf("✓ 测试4通过: k=0 = []\n");

    r = kSmallestPairs(NULL, 0, b2, 3, 3, &size, &cols);
    CHECK(size == 0);
    free(r); free(cols);
    printf("✓ 测试5通过: nums1 空 = []\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
最小堆 (BFS 风格)。nums1[i]+nums2[j] 的"和矩阵"每一行、每一列都是
递增的，因此 (i, j) 弹出后，下一个候选一定是 (i, j+1) 或 (i+1, j)。

为什么是这两个？
    ┌─────────────────────────────────────────────┐
    │  假设当前堆顶 = (i, j)。                       │
    │  与它相邻且未被探索的格子只有：              │
    │    (i, j+1) — 同 i 行的下一个                │
    │    (i+1, j) — 同 j 列的下一个                │
    │  其余格子都被更小的和覆盖。                  │
    └─────────────────────────────────────────────┘

初始化：
    把 (0, 0) 入堆。维护 visited 集合避免重复入堆
    （(i, j+1) 和 (i+1, j) 可能在另一条路径上再次产生）。

图示（nums1=[1,7,11], nums2=[2,4,6]）：

    和矩阵：
    ┌─────────────────────────────────────────────┐
    │        nums2[0]=2  nums2[1]=4  nums2[2]=6  │
    │  n1[0]=1     3         5         7          │
    │  n1[1]=7     9        11        13          │
    │  n1[2]=11   13        15        17          │
    └─────────────────────────────────────────────┘

    取出前 k=3 个最小和：
      1. (3, i=0, j=0) → [1,2]
         推入 (5, 0, 1), (8, 1, 0)
      2. (5, i=0, j=1) → [1,4]
         推入 (7, 0, 2)
      3. (7, i=0, j=2) → [1,6]

时间复杂度：O(k log k)
空间复杂度：O(k) — 堆 + visited
*/
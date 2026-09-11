/*
LeetCode 133. 克隆图 (Clone Graph)

题目描述：
给你无向连通图中一个节点的引用，请你返回该图的深拷贝。
图中的每个节点都包含它的值 val 和其邻接表 neighbors。

示例：
输入：adjList = [[2,4],[1,3],[2,4],[1,3]]
输出：[[2,4],[1,3],[2,4],[1,3]]
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

struct Node {
    int val;
    int numNeighbors;
    struct Node **neighbors;
};

/* 开放寻址哈希表：key 为原节点地址（size_t），value 为克隆出的节点指针 */
typedef struct {
    size_t key;
    struct Node *value;
    int used;
} Entry;

typedef struct {
    Entry *entries;
    int cap;
} HashMap;

static unsigned hash_key(size_t key, int cap) {
    /* key 低 32 位混入黄金比例常数后取模 */
    return (unsigned)((key * 2654435761u) % (size_t)cap);
}

static void map_init(HashMap *m, int cap) {
    m->cap = cap;
    m->entries = calloc((size_t)cap, sizeof(Entry));
}

static void map_free(HashMap *m) {
    free(m->entries);
}

static void map_set(HashMap *m, size_t key, struct Node *value) {
    unsigned h = hash_key(key, m->cap);
    while (m->entries[h].used) h = (h + 1) % (unsigned)m->cap;
    m->entries[h].key = key;
    m->entries[h].value = value;
    m->entries[h].used = 1;
}

static int map_get(HashMap *m, size_t key, struct Node **out) {
    unsigned h = hash_key(key, m->cap);
    while (m->entries[h].used) {
        if (m->entries[h].key == key) {
            *out = m->entries[h].value;
            return 1;
        }
        h = (h + 1) % (unsigned)m->cap;
    }
    return 0;
}

static struct Node* dfs_clone(struct Node *node, HashMap *map) {
    struct Node *existing;
    if (map_get(map, (size_t)node, &existing)) return existing;

    struct Node *clone = malloc(sizeof(*clone));
    clone->val = node->val;
    clone->numNeighbors = node->numNeighbors;
    clone->neighbors = malloc((size_t)node->numNeighbors * sizeof(struct Node*));
    /* 先登记再递归，避免环导致死循环 */
    map_set(map, (size_t)node, clone);

    for (int i = 0; i < node->numNeighbors; i++)
        clone->neighbors[i] = dfs_clone(node->neighbors[i], map);

    return clone;
}

struct Node* cloneGraph(struct Node* node) {
    if (!node) return NULL;
    HashMap map;
    map_init(&map, 16);
    struct Node *res = dfs_clone(node, &map);
    map_free(&map);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 构造图: 1-2-3-4-1 环 */
    struct Node n1 = {1, 2, NULL};
    struct Node n2 = {2, 2, NULL};
    struct Node n3 = {3, 2, NULL};
    struct Node n4 = {4, 2, NULL};
    struct Node *adj1[2] = {&n2, &n4};
    struct Node *adj2[2] = {&n1, &n3};
    struct Node *adj3[2] = {&n2, &n4};
    struct Node *adj4[2] = {&n1, &n3};
    n1.neighbors = adj1;
    n2.neighbors = adj2;
    n3.neighbors = adj3;
    n4.neighbors = adj4;

    struct Node *clone = cloneGraph(&n1);
    CHECK(clone != NULL);
    CHECK(clone != &n1);
    CHECK(clone->val == 1);
    CHECK(clone->numNeighbors == 2);
    CHECK(clone->neighbors[0] != &n2 && clone->neighbors[1] != &n4);
    CHECK(clone->neighbors[0]->val == 2 && clone->neighbors[1]->val == 4);
    printf("✓ 测试1通过: 深拷贝（邻居是新节点且值正确）\n");

    CHECK(cloneGraph(NULL) == NULL);
    printf("✓ 测试2通过: 空节点返回 NULL\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
DFS + 哈希表。用 visited 记录已克隆的节点，避免重复。

关键点：
1. 哈希表的 key 用原节点地址（size_t）而不是值——值可能重复。
2. 先"登记再递归"：创建 clone 后立刻放入哈希表再递归克隆邻居，
   这样遇到环（如 1↔2）不会无限递归，直接命中哈希表返回已有克隆。

图示：

    1 — 2
    |   |
    4 — 3

    ┌─────────────────────────────────────────┐
    │  DFS克隆过程：                         │
    │  克隆1 → {1: clone1}                  │
    │  克隆2 → {1: clone1, 2: clone2}       │
    │  克隆3 → {..., 3: clone3}             │
    │  克隆4 → {..., 4: clone4}             │
    │                                          │
    │  建立邻居关系：                         │
    │  clone1.neighbors = [clone2, clone4]  │
    │  clone2.neighbors = [clone1, clone3]  │
    │  ...                                    │
    └─────────────────────────────────────────┘

时间复杂度：O(V + E)
空间复杂度：O(V)
*/
/*
LeetCode 138. 复制带随机指针的链表 (Copy List with Random Pointer)

题目描述：
给你一个长度为 n 的链表，每个节点包含一个额外的随机指针 random。
该指针可以指向链表中的任何节点或空节点。构造这个链表的深拷贝。

示例：
输入：head = [[7,null],[13,0],[11,4],[10,2],[1,0]]
输出：[[7,null],[13,0],[11,4],[10,2],[1,0]]
*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node *next;
    struct Node *random;
};

struct Node* copyRandomList(struct Node* head) {
    if (!head) return NULL;

    /* 统计链表长度 */
    int n = 0;
    for (struct Node *p = head; p; p = p->next) n++;

    /* 第1遍：按原链顺序创建所有新节点（下标 i 对应原链第 i 个节点） */
    struct Node **nodes = malloc((size_t)n * sizeof(struct Node*));
    struct Node *cur = head;
    for (int i = 0; i < n; i++) {
        nodes[i] = malloc(sizeof(struct Node));
        nodes[i]->val = cur->val;
        nodes[i]->next = NULL;
        nodes[i]->random = NULL;
        cur = cur->next;
    }

    /* 第2遍：连接 next 和 random。
       random 用"原节点地址 → 原链下标"的方式定位（下标即新节点数组下标）。 */
    cur = head;
    for (int i = 0; i < n; i++) {
        if (cur->next) nodes[i]->next = nodes[i + 1];
        if (cur->random) {
            struct Node *p = head;
            int idx = 0;
            while (p && p != cur->random) { p = p->next; idx++; }
            nodes[i]->random = nodes[idx];
        }
        cur = cur->next;
    }

    struct Node *res = nodes[0];
    free(nodes);
    return res;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

/* 构造一个随机链表：arr[i] = {val, random_index}，random_index 为 -1 表示 NULL */
static struct Node* create_random_list(const int arr[][2], int n) {
    struct Node **nodes = malloc((size_t)n * sizeof(struct Node*));
    for (int i = 0; i < n; i++) {
        nodes[i] = malloc(sizeof(struct Node));
        nodes[i]->val = arr[i][0];
        nodes[i]->next = NULL;
        nodes[i]->random = NULL;
    }
    for (int i = 0; i < n; i++) {
        if (i + 1 < n) nodes[i]->next = nodes[i + 1];
        if (arr[i][1] >= 0) nodes[i]->random = nodes[arr[i][1]];
    }
    struct Node *res = n > 0 ? nodes[0] : NULL;
    free(nodes);
    return res;
}

/* 深拷贝序列化为 [val, random_index]（-1 表示 NULL），同时校验深拷贝 */
static int deep_check(struct Node *orig, struct Node *clone, const int arr[][2], int n) {
    if (!orig && !clone) return 1;
    if (!orig || !clone) return 0;
    struct Node *o = orig, *c = clone;
    for (int i = 0; i < n; i++) {
        if (o->val != arr[i][0]) return 0;
        if (c->val != arr[i][0]) return 0;
        if (c == o) return 0; /* 新节点必须不同于原节点 */
        /* random 索引一致 */
        struct Node *op = o->random, *cp = c->random;
        int oi = -1, ci = -1;
        struct Node *scan = orig;
        for (int k = 0; scan; k++, scan = scan->next)
            if (scan == op) { oi = k; break; }
        scan = clone;
        for (int k = 0; scan; k++, scan = scan->next)
            if (scan == cp) { ci = k; break; }
        if (oi != ci) return 0;
        if (op != NULL && cp != NULL && (cp == op)) return 0; /* random 是新节点 */
        o = o->next;
        c = c->next;
    }
    return 1;
}

int main(void) {
    /* 测试1 */
    int a1[][2] = {{7, -1}, {13, 0}, {11, 4}, {10, 2}, {1, 0}};
    struct Node *h1 = create_random_list(a1, 5);
    struct Node *c1 = copyRandomList(h1);
    CHECK(deep_check(h1, c1, a1, 5));
    printf("✓ 测试1通过\n");

    /* 测试2 */
    int a2[][2] = {{1, 1}, {2, 1}};
    struct Node *h2 = create_random_list(a2, 2);
    struct Node *c2 = copyRandomList(h2);
    CHECK(deep_check(h2, c2, a2, 2));
    printf("✓ 测试2通过\n");

    /* 测试3 */
    int a3[][2] = {{3, -1}, {3, 0}, {3, -1}};
    struct Node *h3 = create_random_list(a3, 3);
    struct Node *c3 = copyRandomList(h3);
    CHECK(deep_check(h3, c3, a3, 3));
    printf("✓ 测试3通过\n");

    /* 测试4：空链表 */
    CHECK(copyRandomList(NULL) == NULL);
    printf("✓ 测试4通过: 空链表\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
使用哈希表建立原节点到新节点的映射，然后连接新节点的 next 和 random。
（C 实现用"原链下标"映射：先按顺序创建新节点数组，random 通过扫描原链求下标。）

图示：

    原链表: 7 → 13 → 11 → 10 → 1
            ↑    ↑    ↑    ↑    ↑
           None  0    4    2    0

    第1步：创建所有新节点
    ┌─────────────────────────────────────────┐
    │  原节点  →  新节点                      │
    │  7      →  7'                           │
    │  13     →  13'                          │
    │  11     →  11'                          │
    │  10     →  10'                          │
    │  1      →  1'                           │
    └─────────────────────────────────────────┘

    第2步：连接 next 和 random
    ┌─────────────────────────────────────────┐
    │  7'  →  13' → 11' → 10' → 1'          │
    │  ↑      ↑     ↑     ↑     ↑            │
    │  None   7'    11'   10'   7'           │
    │  (random)                                │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(n)
*/
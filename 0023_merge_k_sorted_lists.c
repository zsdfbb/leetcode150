/*
LeetCode 23. 合并K个升序链表 (Merge k Sorted Lists)

题目描述：
给你一个链表数组，每个链表都已经按升序排列。请你将所有链表合并到一个升序链表中。

示例：
输入：lists = [[1,4,5],[1,3,4],[2,6]]
输出：[1,1,2,3,4,4,5,6]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/* 数组实现的最小堆，存放各链表当前头节点 */
static void heap_push(struct ListNode **h, int *n, struct ListNode *node) {
    int i = (*n)++;
    h[i] = node;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p]->val <= h[i]->val) break;
        struct ListNode *t = h[p];
        h[p] = h[i];
        h[i] = t;
        i = p;
    }
}

static struct ListNode* heap_pop(struct ListNode **h, int *n) {
    struct ListNode *top = h[0];
    h[0] = h[--(*n)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < *n && h[l]->val < h[m]->val) m = l;
        if (r < *n && h[r]->val < h[m]->val) m = r;
        if (m == i) break;
        struct ListNode *t = h[m];
        h[m] = h[i];
        h[i] = t;
        i = m;
    }
    return top;
}

struct ListNode* mergeKLists(struct ListNode** lists, int listsSize) {
    int cap = listsSize > 0 ? listsSize : 1;
    struct ListNode **heap = malloc(sizeof(struct ListNode*) * (size_t)cap);
    int hn = 0;

    for (int i = 0; i < listsSize; i++)
        if (lists[i]) heap_push(heap, &hn, lists[i]);

    struct ListNode dummy = {0, NULL};
    struct ListNode *cur = &dummy;

    while (hn > 0) {
        struct ListNode *node = heap_pop(heap, &hn);
        cur->next = node;
        cur = node;
        if (node->next) heap_push(heap, &hn, node->next);
    }

    free(heap);
    return dummy.next;
}

struct ListNode* create_list(int *arr, int n) {
    struct ListNode dummy = {0, NULL};
    struct ListNode *cur = &dummy;
    for (int i = 0; i < n; i++) {
        struct ListNode *node = malloc(sizeof(*node));
        node->val = arr[i];
        node->next = NULL;
        cur->next = node;
        cur = node;
    }
    return dummy.next;
}

int to_array(struct ListNode *head, int *out) {
    int n = 0;
    while (head) {
        out[n++] = head->val;
        head = head->next;
    }
    return n;
}

void free_list(struct ListNode *head) {
    while (head) {
        struct ListNode *next = head->next;
        free(head);
        head = next;
    }
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    int a1[] = {1, 4, 5};
    int a2[] = {1, 3, 4};
    int a3[] = {2, 6};
    struct ListNode *lists[3];
    lists[0] = create_list(a1, 3);
    lists[1] = create_list(a2, 3);
    lists[2] = create_list(a3, 2);

    struct ListNode *merged = mergeKLists(lists, 3);
    int out[8];
    int n = to_array(merged, out);
    int expect[] = {1, 1, 2, 3, 4, 4, 5, 6};
    int ok = (n == 8);
    for (int i = 0; i < 8 && ok; i++) if (out[i] != expect[i]) ok = 0;
    CHECK(ok);
    free_list(merged);
    printf("✓ 测试1通过: 合并3个链表\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
使用最小堆维护K个链表的当前头节点，每次弹出最小值，然后将该链表的下一个节点入堆。

图示：

    lists = [[1,4,5], [1,3,4], [2,6]]

    ┌─────────────────────────────────────────┐
    │  初始堆：                               │
    │  [(1, 0, node1), (1, 1, node2), (2, 2, node3)]│
    │                                          │
    │  弹出 (1, 0) → 结果: [1]               │
    │  堆: [(1, 1), (2, 2), (4, 0)]          │
    │                                          │
    │  弹出 (1, 1) → 结果: [1, 1]            │
    │  堆: [(2, 2), (3, 1), (4, 0)]          │
    │                                          │
    │  弹出 (2, 2) → 结果: [1, 1, 2]         │
    │  堆: [(3, 1), (4, 0), (6, 2)]          │
    │                                          │
    │  弹出 (3, 1) → 结果: [1, 1, 2, 3]     │
    │  堆: [(4, 0), (4, 1), (6, 2)]          │
    │                                          │
    │  弹出 (4, 0) → 结果: [1, 1, 2, 3, 4]  │
    │  堆: [(4, 1), (5, 0), (6, 2)]          │
    │                                          │
    │  ... 继续直到堆为空                      │
    │                                          │
    │  最终结果: [1, 1, 2, 3, 4, 4, 5, 6]    │
    └─────────────────────────────────────────┘

时间复杂度：O(N log K)，N是所有节点总数，K是链表数
空间复杂度：O(K)，堆的大小
*/

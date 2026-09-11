/*
LeetCode 206. 反转链表 (Reverse Linked List)

题目描述：
给你单链表的头节点 head，请你反转链表，并返回反转后的链表。

示例：
输入: head = [1,2,3,4,5]
输出: [5,4,3,2,1]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* reverseList(struct ListNode* head) {
    struct ListNode *prev = NULL;
    struct ListNode *cur = head;

    while (cur) {
        struct ListNode *nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    return prev;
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
    int out[8];

    /* 测试1 */
    int a1[] = {1, 2, 3, 4, 5};
    struct ListNode *r = reverseList(create_list(a1, 5));
    int n = to_array(r, out);
    CHECK(n == 5 && out[0] == 5 && out[1] == 4 && out[2] == 3 && out[3] == 2 && out[4] == 1);
    free_list(r);
    printf("✓ 测试1通过: [1,2,3,4,5] -> [5,4,3,2,1]\n");

    /* 测试2 */
    int a2[] = {1, 2};
    r = reverseList(create_list(a2, 2));
    n = to_array(r, out);
    CHECK(n == 2 && out[0] == 2 && out[1] == 1);
    free_list(r);
    printf("✓ 测试2通过: [1,2] -> [2,1]\n");

    /* 测试3 */
    r = reverseList(NULL);
    CHECK(r == NULL);
    printf("✓ 测试3通过: None -> None\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
逐个反转指针方向。维护 prev、current、next 三个指针。

图示：

    head = 1 → 2 → 3 → 4 → 5

    ┌─────────────────────────────────────────┐
    │  初始: prev=None, current=1            │
    │                                          │
    │  步骤1:                                 │
    │  next = 2                               │
    │  1 → None                               │
    │  prev=1, current=2                      │
    │                                          │
    │  步骤2:                                 │
    │  next = 3                               │
    │  2 → 1 → None                           │
    │  prev=2, current=3                      │
    │                                          │
    │  步骤3:                                 │
    │  next = 4                               │
    │  3 → 2 → 1 → None                       │
    │  prev=3, current=4                      │
    │                                          │
    │  步骤4:                                 │
    │  next = 5                               │
    │  4 → 3 → 2 → 1 → None                   │
    │  prev=4, current=5                      │
    │                                          │
    │  步骤5:                                 │
    │  next = None                            │
    │  5 → 4 → 3 → 2 → 1 → None               │
    │  prev=5, current=None                   │
    │                                          │
    │  返回 prev=5                            │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
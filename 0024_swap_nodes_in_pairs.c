/*
LeetCode 24. 两两交换链表中的节点 (Swap Nodes in Pairs)

题目描述：
给你一个链表，两两交换其中相邻的节点，并返回交换后的链表。
你不能只是单纯的改变节点内部的值，而是需要实际的进行节点交换。

示例：
输入：head = [1,2,3,4]
输出：[2,1,4,3]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* swapPairs(struct ListNode* head) {
    struct ListNode dummy = {0, head};
    struct ListNode *prev = &dummy;

    while (prev->next && prev->next->next) {
        struct ListNode *first = prev->next;
        struct ListNode *second = first->next;

        first->next = second->next;
        second->next = first;
        prev->next = second;

        prev = first;
    }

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
    int out[8];

    int a1[] = {1, 2, 3, 4};
    struct ListNode *h = create_list(a1, 4);
    struct ListNode *r = swapPairs(h);
    int n = to_array(r, out);
    CHECK(n == 4 && out[0] == 2 && out[1] == 1 && out[2] == 4 && out[3] == 3);
    free_list(r);
    printf("✓ 测试1通过\n");

    int a2[] = {1, 2, 3};
    h = create_list(a2, 3);
    r = swapPairs(h);
    n = to_array(r, out);
    CHECK(n == 3 && out[0] == 2 && out[1] == 1 && out[2] == 3);
    free_list(r);
    printf("✓ 测试2通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
用哑节点简化头节点处理，每次交换两个相邻节点。

图示：

    1 → 2 → 3 → 4

    ┌─────────────────────────────────────────┐
    │  dummy → 1 → 2 → 3 → 4                │
    │  prev   first second                   │
    │                                          │
    │  交换 1 和 2:                           │
    │  dummy → 2 → 1 → 3 → 4                │
    │  prev = 1                               │
    │                                          │
    │  交换 3 和 4:                           │
    │  dummy → 2 → 1 → 4 → 3                │
    │                                          │
    │  结果: [2, 1, 4, 3]                    │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/

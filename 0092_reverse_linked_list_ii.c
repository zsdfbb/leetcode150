/*
LeetCode 92. 反转链表 II (Reverse Linked List II)

题目描述：
给你单链表的头指针 head 和两个整数 left 和 right，其中 left <= right。
请你反转从位置 left 到位置 right 的链表节点，返回反转后的链表。

示例：
输入：head = [1,2,3,4,5], left = 2, right = 4
输出：[1,4,3,2,5]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* reverseBetween(struct ListNode* head, int left, int right) {
    if (!head || left == right) return head;

    struct ListNode dummy = {0, head};
    struct ListNode *prev = &dummy;

    for (int i = 0; i < left - 1; i++) {
        prev = prev->next;
    }

    struct ListNode *current = prev->next;
    for (int i = 0; i < right - left; i++) {
        struct ListNode *next_node = current->next;
        current->next = next_node->next;
        next_node->next = prev->next;
        prev->next = next_node;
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

    int a1[] = {1, 2, 3, 4, 5};
    struct ListNode *h = create_list(a1, 5);
    struct ListNode *r = reverseBetween(h, 2, 4);
    int n = to_array(r, out);
    CHECK(n == 5 && out[0] == 1 && out[1] == 4 && out[2] == 3 && out[3] == 2 && out[4] == 5);
    free_list(r);
    printf("✓ 测试1通过: 反转位置2到4\n");

    int a2[] = {5};
    h = create_list(a2, 1);
    r = reverseBetween(h, 1, 1);
    n = to_array(r, out);
    CHECK(n == 1 && out[0] == 5);
    free_list(r);
    printf("✓ 测试2通过: 单节点\n");

    int a3[] = {1, 2, 3};
    h = create_list(a3, 3);
    r = reverseBetween(h, 1, 3);
    n = to_array(r, out);
    CHECK(n == 3 && out[0] == 3 && out[1] == 2 && out[2] == 1);
    free_list(r);
    printf("✓ 测试3通过: 反转全部\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
找到反转区间的前一个节点，然后逐个将节点插入到反转位置。

图示：

    head = 1 → 2 → 3 → 4 → 5, left=2, right=4

    ┌─────────────────────────────────────────┐
    │  prev 指向位置1: 1                      │
    │  current 指向位置2: 2                   │
    │                                          │
    │  反转过程（3次操作）：                   │
    │                                          │
    │  1→2→3→4→5 → 1→3→2→4→5                 │
    │  1→3→2→4→5 → 1→4→3→2→5                 │
    │                                          │
    │  结果: 1 → 4 → 3 → 2 → 5               │
    └─────────────────────────────────────────┘

    详细步骤：
    ┌─────────────────────────────────────────┐
    │  步骤1: 把3插到2前面                    │
    │  prev(1) → 3 → 2 → 4 → 5              │
    │                                          │
    │  步骤2: 把4插到3前面                    │
    │  prev(1) → 4 → 3 → 2 → 5              │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
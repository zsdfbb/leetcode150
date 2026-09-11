/*
LeetCode 61. 旋转链表 (Rotate List)

题目描述：
给你一个链表的头节点 head，旋转链表，将链表每个节点向右移动 k 个位置。

示例：
输入：head = [1,2,3,4,5], k = 2
输出：[4,5,1,2,3]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* rotateRight(struct ListNode* head, int k) {
    if (!head || !head->next || k == 0) return head;

    /* 计算长度并找到尾节点 */
    int length = 1;
    struct ListNode *tail = head;
    while (tail->next) {
        tail = tail->next;
        length++;
    }

    k %= length;
    if (k == 0) return head;

    /* 找到新的尾节点: 位置 length - k - 1 */
    struct ListNode *new_tail = head;
    for (int i = 0; i < length - k - 1; i++) new_tail = new_tail->next;

    struct ListNode *new_head = new_tail->next;
    new_tail->next = NULL;
    tail->next = head;

    return new_head;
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
    struct ListNode *r = rotateRight(h, 2);
    int n = to_array(r, out);
    CHECK(n == 5 && out[0] == 4 && out[1] == 5 && out[2] == 1 && out[3] == 2 && out[4] == 3);
    free_list(r);
    printf("✓ 测试1通过: [1,2,3,4,5], k=2\n");

    int a2[] = {0, 1, 2};
    h = create_list(a2, 3);
    r = rotateRight(h, 4);
    n = to_array(r, out);
    CHECK(n == 3 && out[0] == 2 && out[1] == 0 && out[2] == 1);
    free_list(r);
    printf("✓ 测试2通过: [0,1,2], k=4\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
成环后断开。先连成环，再找新的断开位置。

图示：

    head = 1 → 2 → 3 → 4 → 5, k = 2

    ┌─────────────────────────────────────────┐
    │  第1步：连成环                          │
    │  1 → 2 → 3 → 4 → 5 → 1 (环)          │
    │                                          │
    │  第2步：找新尾节点                       │
    │  length = 5, k = 2                      │
    │  新尾在位置 5-2-1 = 2 (节点3)          │
    │                                          │
    │  第3步：断开                            │
    │  1 → 2 → 3 → 4 → 5                     │
    │              ↑     ↓                     │
    │              └─────┘ (新头=4)           │
    │                                          │
    │  结果: 4 → 5 → 1 → 2 → 3               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
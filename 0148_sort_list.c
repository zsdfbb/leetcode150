/*
LeetCode 148. 排序链表 (Sort List)

题目描述：
给你链表的头结点 head，请将其按升序排列并返回排序后的链表。要求 O(n log n) 时间复杂度。

示例：
输入：head = [4,2,1,3]
输出：[1,2,3,4]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* sortList(struct ListNode* head) {
    if (!head || !head->next) return head;

    /* 快慢指针找中点: slow 停在左半末尾 */
    struct ListNode *slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    struct ListNode *mid = slow->next;
    slow->next = NULL;

    struct ListNode *left = sortList(head);
    struct ListNode *right = sortList(mid);

    /* 合并两个有序链表 */
    struct ListNode dummy = {0, NULL};
    struct ListNode *cur = &dummy;
    while (left && right) {
        if (left->val <= right->val) {
            cur->next = left;
            left = left->next;
        } else {
            cur->next = right;
            right = right->next;
        }
        cur = cur->next;
    }
    cur->next = left ? left : right;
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

    int a1[] = {4, 2, 1, 3};
    struct ListNode *h = create_list(a1, 4);
    struct ListNode *r = sortList(h);
    int n = to_array(r, out);
    CHECK(n == 4 && out[0] == 1 && out[1] == 2 && out[2] == 3 && out[3] == 4);
    free_list(r);
    printf("✓ 测试1通过: [4,2,1,3] -> [1,2,3,4]\n");

    int a2[] = {3, 2, 4, 5, 1};
    h = create_list(a2, 5);
    r = sortList(h);
    n = to_array(r, out);
    CHECK(n == 5 && out[0] == 1 && out[1] == 2 && out[2] == 3 && out[3] == 4 && out[4] == 5);
    free_list(r);
    printf("✓ 测试2通过: [3,2,4,5,1] -> [1,2,3,4,5]\n");

    int a3[] = {1};
    h = create_list(a3, 1);
    r = sortList(h);
    n = to_array(r, out);
    CHECK(n == 1 && out[0] == 1);
    free_list(r);
    printf("✓ 测试3通过: 单节点\n");

    r = sortList(NULL);
    n = to_array(r, out);
    CHECK(n == 0);
    printf("✓ 测试4通过: 空链表\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

归并排序：找中点，递归排序左右，合并两个有序链表。

图示：

    head = [4, 2, 1, 3]

    ┌─────────────────────────────────────────┐
    │  慢指针 slow, 快指针 fast 找中点:      │
    │  4 → 2 → 1 → 3                         │
    │  s        f            (slow 停在 2)   │
    │                                          │
    │  切分: [4, 2] 和 [1, 3]                │
    │                                          │
    │  递归排序左: [4,2] → [2,4]             │
    │  递归排序右: [1,3] → [1,3]             │
    │                                          │
    │  合并: [2,4] 与 [1,3]                  │
    │  2>1 →取1, 2<3 →取2, 4>3 →取3, 4      │
    │  结果: [1, 2, 3, 4]                    │
    └─────────────────────────────────────────┘

时间复杂度：O(n log n)
空间复杂度：O(log n)，递归调用栈深度
*/
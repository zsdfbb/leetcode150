/*
LeetCode 25. K 个一组翻转链表 (Reverse Nodes in k-Group)

题目描述：
给你链表的头节点 head，每 k 个节点一组进行翻转，请你返回修改后的链表。
k 是正整数，且小于或等于链表的长度。如果节点总数不是 k 的整数倍，
那么请将最后剩余的节点保持原有顺序。

示例：
输入：head = [1,2,3,4,5], k = 2
输出：[2,1,4,3,5]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* reverseKGroup(struct ListNode* head, int k) {
    struct ListNode dummy = {0, head};
    struct ListNode *prev_group = &dummy;

    while (1) {
        /* 检查剩余节点是否够 k 个 */
        struct ListNode *check = prev_group;
        for (int i = 0; i < k; i++) {
            check = check->next;
            if (!check) return dummy.next;
        }

        /* 翻转这一组 [group_start, group_end) */
        struct ListNode *group_start = prev_group->next;
        struct ListNode *group_end = check->next;

        struct ListNode *prev = group_end;
        struct ListNode *cur = group_start;
        while (cur != group_end) {
            struct ListNode *nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }

        prev_group->next = prev;
        prev_group = group_start;
    }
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
    struct ListNode *r = reverseKGroup(h, 2);
    int n = to_array(r, out);
    CHECK(n == 5 && out[0] == 2 && out[1] == 1 && out[2] == 4 && out[3] == 3 && out[4] == 5);
    free_list(r);
    printf("✓ 测试1通过: k=2\n");

    h = create_list(a1, 5);
    r = reverseKGroup(h, 3);
    n = to_array(r, out);
    CHECK(n == 5 && out[0] == 3 && out[1] == 2 && out[2] == 1 && out[3] == 4 && out[4] == 5);
    free_list(r);
    printf("✓ 测试2通过: k=3\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
分组翻转。每 k 个一组，翻转后连接，剩余不足 k 个保持原样。

图示：

    head = 1 → 2 → 3 → 4 → 5, k = 2

    ┌─────────────────────────────────────────┐
    │  第1组: [1, 2] → 翻转 → [2, 1]         │
    │  第2组: [3, 4] → 翻转 → [4, 3]         │
    │  剩余: [5] → 保持                       │
    │                                          │
    │  结果: 2 → 1 → 4 → 3 → 5               │
    └─────────────────────────────────────────┘

    k = 3
    ┌─────────────────────────────────────────┐
    │  第1组: [1, 2, 3] → 翻转 → [3, 2, 1]  │
    │  剩余: [4, 5] → 保持（不足k个）        │
    │                                          │
    │  结果: 3 → 2 → 1 → 4 → 5               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/

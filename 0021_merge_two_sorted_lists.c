/*
LeetCode 21. 合并两个有序链表 (Merge Two Sorted Lists)

题目描述：
将两个升序链表合并为一个新的升序链表并返回。新链表是通过拼接给定的两个链表的所有节点组成的。

示例：
输入: l1 = [1,2,4], l2 = [1,3,4]
输出: [1,1,2,3,4,4]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* mergeTwoLists(struct ListNode* list1, struct ListNode* list2) {
    struct ListNode dummy = {0, NULL};
    struct ListNode *cur = &dummy;

    while (list1 && list2) {
        if (list1->val <= list2->val) {
            cur->next = list1;
            list1 = list1->next;
        } else {
            cur->next = list2;
            list2 = list2->next;
        }
        cur = cur->next;
    }

    cur->next = list1 ? list1 : list2;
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
    int a1[] = {1, 2, 4};
    int a2[] = {1, 3, 4};
    struct ListNode *l1 = create_list(a1, 3);
    struct ListNode *l2 = create_list(a2, 3);

    struct ListNode *merged = mergeTwoLists(l1, l2);
    int out[6];
    int n = to_array(merged, out);
    CHECK(n == 6 && out[0] == 1 && out[1] == 1 && out[2] == 2 && out[3] == 3 && out[4] == 4 && out[5] == 4);
    free_list(merged);
    printf("✓ 测试1通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针，每次选较小的节点接到结果链表。

图示：

    l1: 1 → 2 → 4
    l2: 1 → 3 → 4

    ┌─────────────────────────────────────────┐
    │  比较 1 和 1 → 选 l1 的 1             │
    │  比较 2 和 1 → 选 l2 的 1             │
    │  比较 2 和 3 → 选 l1 的 2             │
    │  比较 4 和 3 → 选 l2 的 3             │
    │  比较 4 和 4 → 选 l1 的 4             │
    │  l2 剩余 4 → 接上                     │
    │                                          │
    │  结果: 1→1→2→3→4→4                     │
    └─────────────────────────────────────────┘

时间复杂度：O(m + n)
空间复杂度：O(1)
*/
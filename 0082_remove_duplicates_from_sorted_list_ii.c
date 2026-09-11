/*
LeetCode 82. 删除排序链表中的重复元素 II (Remove Duplicates from Sorted List II)

题目描述：
给定一个已排序的链表的头 head，删除原始链表中所有重复数字的节点，
只留下原始链表中没有重复出现的数字。返回已排序的链表。

示例：
输入：head = [1,2,3,3,4,4,5]
输出：[1,2,5]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* deleteDuplicates(struct ListNode* head) {
    struct ListNode dummy = {0, head};
    struct ListNode *prev = &dummy;

    while (prev->next) {
        struct ListNode *curr = prev->next;
        if (curr->next && curr->val == curr->next->val) {
            while (curr->next && curr->val == curr->next->val) {
                curr = curr->next;
            }
            prev->next = curr->next;
        } else {
            prev = prev->next;
        }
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

    int a1[] = {1, 2, 3, 3, 4, 4, 5};
    struct ListNode *h = create_list(a1, 7);
    struct ListNode *r = deleteDuplicates(h);
    int n = to_array(r, out);
    CHECK(n == 3 && out[0] == 1 && out[1] == 2 && out[2] == 5);
    free_list(r);
    printf("✓ 测试1通过: [1,2,3,3,4,4,5] -> [1,2,5]\n");

    int a2[] = {1, 1, 1, 2, 3};
    h = create_list(a2, 5);
    r = deleteDuplicates(h);
    n = to_array(r, out);
    CHECK(n == 2 && out[0] == 2 && out[1] == 3);
    free_list(r);
    printf("✓ 测试2通过: [1,1,1,2,3] -> [2,3]\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

使用哑节点和前驱指针，当发现重复值时跳过所有重复节点。

图示：

    head = 1 → 2 → 3 → 3 → 4 → 4 → 5

    加哑节点：
    dummy → 1 → 2 → 3 → 3 → 4 → 4 → 5
    prev   curr

    ┌─────────────────────────────────────────┐
    │  prev 指向 dummy                         │
    │  检查 curr=1: 1 与 2 不同 → prev 后移   │
    │  检查 curr=2: 2 与 3 不同 → prev 后移   │
    │  检查 curr=3: 3 与 3 相同 → 跳过所有3   │
    │    prev.next = curr.next (指向4)        │
    │  检查 curr=4: 4 与 4 相同 → 跳过所有4   │
    │    prev.next = curr.next (指向5)        │
    │  检查 curr=5: 无后继 → prev 后移        │
    │                                          │
    │  结果: 1 → 2 → 5                        │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
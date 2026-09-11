/*
LeetCode 141. 环形链表 (Linked List Cycle)

题目描述：
给你一个链表的头节点 head，判断链表中是否有环。
如果链表中存在环，则返回 true；否则返回 false。

示例：
输入：head = [3,2,0,-4], pos = 1
输出：true
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

int hasCycle(struct ListNode *head) {
    struct ListNode *slow = head;
    struct ListNode *fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return 1;
    }

    return 0;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1: 3 → 2 → 0 → -4 → (回到2) 成环 */
    struct ListNode *n3 = malloc(sizeof(*n3));
    struct ListNode *n2 = malloc(sizeof(*n2));
    struct ListNode *n0 = malloc(sizeof(*n0));
    struct ListNode *n4 = malloc(sizeof(*n4));
    n3->val = 3; n3->next = n2;
    n2->val = 2; n2->next = n0;
    n0->val = 0; n0->next = n4;
    n4->val = -4; n4->next = n2; /* 成环 */

    CHECK(hasCycle(n3) == 1);
    printf("✓ 测试1通过: 有环\n");

    /* 测试2: 单个节点，无环 */
    struct ListNode *only = malloc(sizeof(*only));
    only->val = 1;
    only->next = NULL;
    CHECK(hasCycle(only) == 0);
    printf("✓ 测试2通过: 无环\n");

    CHECK(hasCycle(NULL) == 0);
    printf("✓ 测试3通过: 空链表\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
快慢指针。如果有环，快指针终将追上慢指针。

图示：

    3 → 2 → 0 → -4
        ↑         │
        └─────────┘

    ┌─────────────────────────────────────────┐
    │  slow: 3 → 2 → 0 → -4 → 2 → ...      │
    │  fast: 3 → 0 → 2 → -4 → 0 → ...      │
    │                                          │
    │  在节点2相遇 → 有环                    │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
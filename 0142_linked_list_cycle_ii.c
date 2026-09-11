/*
LeetCode 142. 环形链表 II (Linked List Cycle II)

题目描述：
给定一个链表的头节点 head，返回链表开始入环的第一个节点。如果链表无环，则返回 null。

示例：
输入：head = [3,2,0,-4], pos = 1
输出：tail connects to node index 1
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* detectCycle(struct ListNode *head) {
    struct ListNode *slow = head, *fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            /* 找到相遇点后：slow 从头开始，fast 从相遇点开始，再次相遇即环入口 */
            slow = head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }
    return NULL;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1: 3 -> 2 -> 0 -> -4, -4 指回 2, 环入口是节点 2 (值=2) */
    struct ListNode n0 = {3, NULL};
    struct ListNode n1 = {2, NULL};
    struct ListNode n2 = {0, NULL};
    struct ListNode n3 = {-4, NULL};
    n0.next = &n1;
    n1.next = &n2;
    n2.next = &n3;
    n3.next = &n1;

    CHECK(detectCycle(&n0) == &n1);
    printf("✓ 测试1通过: 环入口 = 节点2\n");

    /* 测试2: 单节点无环 */
    struct ListNode a = {1, NULL};
    CHECK(detectCycle(&a) == NULL);
    printf("✓ 测试2通过: 无环返回 NULL\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
Floyd判圈。找到相遇点后，让一个指针从头开始，一个从相遇点开始，再次相遇就是环入口。

图示：

    3 → 2 → 0 → -4
        ↑         │
        └─────────┘

    ┌─────────────────────────────────────────┐
    │  第1阶段: 找相遇点                     │
    │  slow: 3→2→0→-4→2                     │
    │  fast: 3→0→2→-4→0→2                   │
    │  在节点2相遇                            │
    │                                          │
    │  第2阶段: 找环入口                     │
    │  slow从head: 3→2                       │
    │  fast从相遇点: 2                       │
    │  在节点2相遇 → 环入口                  │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
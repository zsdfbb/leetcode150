/*
LeetCode 160. 相交链表 (Intersection of Two Linked Lists)

题目描述：
给你两个单链表的头节点 headA 和 headB，请你找出并返回两个单链表相交的起始节点。如果不存在相交节点，返回 null。

示例：
输入：intersectVal = 8, listA = [4,1,8,4,5], listB = [5,6,1,8,4,5]
输出：Intersected at '8'
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* getIntersectionNode(struct ListNode *headA, struct ListNode *headB) {
    struct ListNode *a = headA, *b = headB;

    while (a != b) { /* 双指针: 到达末尾后切到另一个链表头 */
        a = a ? a->next : headB;
        b = b ? b->next : headA;
    }
    return a;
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

void free_list(struct ListNode *head) {
    while (head) {
        struct ListNode *next = head->next;
        free(head);
        head = next;
    }
}

/* 释放 head 一直到 stop（不含 stop）的前缀, 用于释放共享公共尾巴时避免二次释放 */
void free_prefix(struct ListNode *head, struct ListNode *stop) {
    while (head && head != stop) {
        struct ListNode *next = head->next;
        free(head);
        head = next;
    }
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 测试1: 共享公共尾巴 [8,4,5]
       A: 4 → 1 → 8 → 4 → 5
       B: 5 → 6 → 1 → 8 → 4 → 5  */
    int common_arr[] = {8, 4, 5};
    int a_arr[] = {4, 1};
    int b_arr[] = {5, 6, 1};
    struct ListNode *common = create_list(common_arr, 3);

    struct ListNode *headA = create_list(a_arr, 2);
    struct ListNode *tail = headA;
    while (tail->next) tail = tail->next;
    tail->next = common;

    struct ListNode *headB = create_list(b_arr, 3);
    tail = headB;
    while (tail->next) tail = tail->next;
    tail->next = common;

    CHECK(getIntersectionNode(headA, headB) == common);
    free_list(headA);        /* 释放 A 前缀 + 公共尾巴 */
    free_prefix(headB, common); /* 释放 B 前缀, 公共尾巴已被上面释放 */
    printf("✓ 测试1通过: 交点 = 节点8\n");

    /* 测试2: 不相交, 返回 NULL */
    int a2[] = {2, 3};
    int a3[] = {1, 4, 5};
    struct ListNode *ha = create_list(a2, 2);
    struct ListNode *hb = create_list(a3, 3);
    CHECK(getIntersectionNode(ha, hb) == NULL);
    free_list(ha);
    free_list(hb);
    printf("✓ 测试2通过: 无交点返回 NULL\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针。两个指针分别遍历两个链表，到末尾后切换到另一个链表头，相遇点即为交点。

图示：

    A: 4 → 1 → 8 → 4 → 5
    B: 5 → 6 → 1 → 8 → 4 → 5

    ┌─────────────────────────────────────────┐
    │  a: 4→1→8→4→5→null→5→6→1→8            │
    │  b: 5→6→1→8→4→5→null→4→1→8            │
    │                                          │
    │  在节点 8 相遇                          │
    │                                          │
    │  为什么有效？                           │
    │  a 走的距离 = A + 交点 + B尾部         │
    │  b 走的距离 = B + 交点 + A尾部         │
    │  距离相同，所以一定相遇                 │
    └─────────────────────────────────────────┘

时间复杂度：O(m + n)
空间复杂度：O(1)
*/
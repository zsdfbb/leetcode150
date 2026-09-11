/*
LeetCode 19. 删除链表的倒数第 N 个结点 (Remove Nth Node From End of List)

题目描述：
给你一个链表，删除链表的倒数第 n 个结点，并且返回链表的头结点。

示例：
输入: head = [1,2,3,4,5], n = 2
输出: [1,2,3,5]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* removeNthFromEnd(struct ListNode* head, int n) {
    struct ListNode dummy = {0, head};
    struct ListNode *slow = &dummy;
    struct ListNode *fast = &dummy;

    for (int i = 0; i < n + 1; i++) {
        fast = fast->next;
    }

    while (fast) {
        slow = slow->next;
        fast = fast->next;
    }

    struct ListNode *to_free = slow->next;
    slow->next = slow->next->next;
    free(to_free);
    return dummy.next;
}

struct ListNode* create_list(int *arr, int n) {
    struct ListNode dummy = {0, NULL};
    struct ListNode *cur = &dummy;
    for (int i = 0; i < n; i++) {
        cur->next = malloc(sizeof(struct ListNode));
        cur->next->val = arr[i];
        cur->next->next = NULL;
        cur = cur->next;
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

static int eq(int *a, int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

int main(void) {
    int out[16], n;

    int a1[] = {1, 2, 3, 4, 5};
    struct ListNode *r = removeNthFromEnd(create_list(a1, 5), 2);
    n = to_array(r, out);
    CHECK(n == 4 && eq(out, (int[]){1, 2, 3, 5}, 4));
    free_list(r);
    printf("✓ 测试1通过: 删除倒数第2个\n");

    int a2[] = {1};
    r = removeNthFromEnd(create_list(a2, 1), 1);
    n = to_array(r, out);
    CHECK(n == 0);
    free_list(r);
    printf("✓ 测试2通过: 删除唯一节点\n");

    int a3[] = {1, 2};
    r = removeNthFromEnd(create_list(a3, 2), 1);
    n = to_array(r, out);
    CHECK(n == 1 && eq(out, (int[]){1}, 1));
    free_list(r);
    printf("✓ 测试3通过: 删除倒数第1个\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
双指针。快指针先走 n+1 步，然后一起走，快指针到末尾时慢指针在要删除节点的前一个。

图示：

    head = 1 → 2 → 3 → 4 → 5, n = 2

    ┌─────────────────────────────────────────┐
    │  初始: slow=dummy, fast=dummy           │
    │  fast 先走 n+1=3 步                     │
    │                                          │
    │  slow: dummy(0)                         │
    │  fast: 3                                │
    │                                          │
    │  一起走直到 fast=None                   │
    │  slow: 3 (要删除节点的前一个)           │
    │  fast: None                              │
    │                                          │
    │  slow.next = slow.next.next             │
    │  删除节点 4                              │
    │  结果: 1 → 2 → 3 → 5                   │
    └─────────────────────────────────────────┘

为什么快指针先走 n+1 步？
- 这样当 fast 到末尾时，slow 恰好在要删除节点的前一个位置
- 方便直接删除

时间复杂度：O(L)
空间复杂度：O(1)
*/
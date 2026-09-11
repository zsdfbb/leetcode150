/*
LeetCode 86. 分隔链表 (Partition List)

题目描述：
给你一个链表的头节点 head 和一个特定值 x，请你对链表进行分隔，
使得所有小于 x 的节点都出现在大于或等于 x 的节点之前。
你应当保留两个分区中每个节点的初始相对位置。

示例：
输入：head = [1,4,3,2,5,2], x = 3
输出：[1,2,2,4,3,5]
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* partition(struct ListNode* head, int x) {
    struct ListNode small_dummy = {0, NULL};
    struct ListNode large_dummy = {0, NULL};
    struct ListNode *small = &small_dummy;
    struct ListNode *large = &large_dummy;

    while (head) {
        if (head->val < x) {
            small->next = head;
            small = small->next;
        } else {
            large->next = head;
            large = large->next;
        }
        head = head->next;
    }

    large->next = NULL;
    small->next = large_dummy.next;
    return small_dummy.next;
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

    int a1[] = {1, 4, 3, 2, 5, 2};
    struct ListNode *h = create_list(a1, 6);
    struct ListNode *r = partition(h, 3);
    int n = to_array(r, out);
    CHECK(n == 6 && out[0] == 1 && out[1] == 2 && out[2] == 2 && out[3] == 4 && out[4] == 3 && out[5] == 5);
    free_list(r);
    printf("✓ 测试1通过: [1,4,3,2,5,2], x=3\n");

    int a2[] = {2, 1};
    h = create_list(a2, 2);
    r = partition(h, 2);
    n = to_array(r, out);
    CHECK(n == 2 && out[0] == 1 && out[1] == 2);
    free_list(r);
    printf("✓ 测试2通过: [2,1], x=2\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
创建两个链表：一个存小于 x 的节点，一个存大于等于 x 的节点，最后拼接。

图示：

    head = 1 → 4 → 3 → 2 → 5 → 2, x = 3

    ┌─────────────────────────────────────────┐
    │  small: 1 → 2 → 2                       │
    │  large: 4 → 3 → 5                       │
    │                                          │
    │  连接: 1 → 2 → 2 → 4 → 3 → 5           │
    └─────────────────────────────────────────┘

    遍历过程：
    ┌─────────────────────────────────────────┐
    │  1 < 3 → small: 1                       │
    │  4 >= 3 → large: 4                      │
    │  3 >= 3 → large: 4 → 3                  │
    │  2 < 3 → small: 1 → 2                   │
    │  5 >= 3 → large: 4 → 3 → 5              │
    │  2 < 3 → small: 1 → 2 → 2               │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(1)
*/
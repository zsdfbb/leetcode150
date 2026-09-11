/*
LeetCode 2. 两数相加 (Add Two Numbers)

题目描述：
给你两个非空链表，表示两个非负整数。它们每位数字都是按逆序存储的，
并且每个节点只能存储一位数字。请你将两个数相加，并以相同形式返回一个表示和的链表。

示例：
输入: l1 = [2,4,3], l2 = [5,6,4]
输出: [7,0,8]
解释: 342 + 465 = 807
*/
#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    struct ListNode dummy = {0, NULL};
    struct ListNode *cur = &dummy;
    int carry = 0;

    while (l1 || l2 || carry) {
        int v1 = l1 ? l1->val : 0;
        int v2 = l2 ? l2->val : 0;
        int sum = v1 + v2 + carry;
        carry = sum / 10;

        cur->next = malloc(sizeof(struct ListNode));
        cur->next->val = sum % 10;
        cur->next->next = NULL;
        cur = cur->next;

        if (l1) l1 = l1->next;
        if (l2) l2 = l2->next;
    }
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

    int a1[] = {2, 4, 3};
    int a2[] = {5, 6, 4};
    struct ListNode *r = addTwoNumbers(create_list(a1, 3), create_list(a2, 3));
    n = to_array(r, out);
    CHECK(n == 3 && eq(out, (int[]){7, 0, 8}, 3));
    free_list(r);
    printf("✓ 测试1通过: [2,4,3] + [5,6,4] = [7,0,8]\n");

    int b1[] = {9, 9, 9};
    int b2[] = {1};
    r = addTwoNumbers(create_list(b1, 3), create_list(b2, 1));
    n = to_array(r, out);
    CHECK(n == 4 && eq(out, (int[]){0, 0, 0, 1}, 4));
    free_list(r);
    printf("✓ 测试2通过: [9,9,9] + [1] = [0,0,0,1]\n");

    int c1[] = {9, 9, 9, 9, 9, 9, 9};
    int c2[] = {9, 9, 9, 9};
    r = addTwoNumbers(create_list(c1, 7), create_list(c2, 4));
    n = to_array(r, out);
    CHECK(n == 8 && eq(out, (int[]){8, 9, 9, 9, 0, 0, 0, 1}, 8));
    free_list(r);
    printf("✓ 测试3通过: 不同长度链表\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
模拟加法运算，从最低位开始逐位相加，处理进位。

图示：

    l1:    2 → 4 → 3    (表示 342)
    l2:    5 → 6 → 4    (表示 465)

    计算过程：
    ┌──────────────────────────────────────┐
    │  个位: 2 + 5 + 0(进位) = 7          │
    │  写入 7，进位 0                       │
    │                                      │
    │  十位: 4 + 6 + 0(进位) = 10         │
    │  写入 0，进位 1                       │
    │                                      │
    │  百位: 3 + 4 + 1(进位) = 8          │
    │  写入 8，进位 0                       │
    └──────────────────────────────────────┘

    结果: 7 → 0 → 8    (表示 807)

算法步骤：
1. 创建哑节点（方便处理头节点）
2. 同时遍历两个链表
3. 对于每一对节点，计算 sum = val1 + val2 + carry
4. carry = sum / 10（进位）
5. 新节点的值 = sum % 10
6. 继续下一个节点，直到两个链表都为空且没有进位

边界情况：
- 两个链表长度不同
- 最后有进位
- 一个链表为空

时间复杂度：O(max(m, n))，m 和 n 是两个链表的长度
空间复杂度：O(max(m, n))，结果链表的长度
*/
/*
LeetCode 117. 填充每个节点的下一个右侧节点指针 II (Populating Next Right Pointers in Each Node II)

题目描述：
给定一个二叉树，填充它的每个 next 指针，让这个指针指向其下一个右侧节点。
如果找不到下一个右侧节点，则将 next 指针设置为 NULL。

示例：
输入: root = [1,2,3,4,5,null,7]
输出: [1,#,2,3,#,4,5,7,#]
*/
#include <stdio.h>
#include <stdlib.h>

/* 注意: 此题节点带 next 指针(完全/非完全二叉树通用) */
struct Node {
    int val;
    struct Node *left;
    struct Node *right;
    struct Node *next;
};

struct Node* connect(struct Node* root) {
    if (!root) return NULL;

    struct Node *queue[64];
    int head = 0, tail = 0;
    queue[tail++] = root;

    while (head < tail) {
        int size = tail - head;
        struct Node *prev = NULL;
        for (int i = 0; i < size; i++) {
            struct Node *node = queue[head++];
            if (prev) prev->next = node;
            prev = node;
            if (node->left) queue[tail++] = node->left;
            if (node->right) queue[tail++] = node->right;
        }
    }
    return root;
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: root = [1,2,3,4,5,null,7] */
    struct Node n4 = {4, NULL, NULL, NULL};
    struct Node n5 = {5, NULL, NULL, NULL};
    struct Node n7 = {7, NULL, NULL, NULL};
    struct Node n2 = {2, &n4, &n5, NULL};
    struct Node n3 = {3, NULL, &n7, NULL};
    struct Node n1 = {1, &n2, &n3, NULL};

    struct Node *r = connect(&n1);

    CHECK(r == &n1);
    CHECK(n1.next == NULL);
    CHECK(n2.next == &n3);
    CHECK(n4.next == &n5);
    CHECK(n5.next == &n7);
    printf("✓ 测试通过!\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

层序遍历，每层节点用 next 指针连接。
*/
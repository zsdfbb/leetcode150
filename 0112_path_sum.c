/*
LeetCode 112. 路径总和 (Path Sum)

题目描述：
给你二叉树的根节点 root 和一个表示目标和的整数 targetSum。
判断该树中是否存在根节点到叶子节点的路径，这条路径上所有节点值相加等于目标和 targetSum。

示例：
输入: root = [5,4,8,11,null,13,4,7,2,null,null,null,1], targetSum = 22
输出: true
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

bool hasPathSum(struct TreeNode* root, int targetSum) {
    if (!root) return false;

    if (!root->left && !root->right)
        return root->val == targetSum;

    return hasPathSum(root->left, targetSum - root->val) ||
           hasPathSum(root->right, targetSum - root->val);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

int main(void) {
    /* 建树: [5,4,8,11,null,13,4,7,2,null,null,null,1], 栈上节点直接构造 */
    struct TreeNode n7 = {7, NULL, NULL};
    struct TreeNode n2 = {2, NULL, NULL};
    struct TreeNode n11 = {11, &n7, &n2};
    struct TreeNode n13 = {13, NULL, NULL};
    struct TreeNode n1 = {1, NULL, NULL};
    struct TreeNode n4r = {4, NULL, &n1};
    struct TreeNode n8 = {8, &n13, &n4r};
    struct TreeNode n4 = {4, &n11, NULL};
    struct TreeNode n5 = {5, &n4, &n8};

    CHECK(hasPathSum(&n5, 22) == true);
    printf("✓ 测试1通过\n");

    /* 测试2: root = [1,2,3], targetSum = 5 -> false */
    struct TreeNode n2b = {2, NULL, NULL};
    struct TreeNode n3b = {3, NULL, NULL};
    struct TreeNode n1b = {1, &n2b, &n3b};
    CHECK(hasPathSum(&n1b, 5) == false);
    printf("✓ 测试2通过\n");

    /* 测试3: 空树 -> false */
    CHECK(hasPathSum(NULL, 0) == false);
    printf("✓ 测试3通过\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
递归，每次减去当前节点值，到达叶子时判断剩余值是否为0。

图示：

         5
        / \
       4   8
      /   / \
     11  13  4
    /  \      \
   7    2      1

    ┌─────────────────────────────────────────┐
    │  路径: 5→4→11→2                        │
    │  5+4+11+2 = 22 ✓                       │
    │                                          │
    │  递归过程：                             │
    │  22-5=17, 17-4=13, 13-11=2, 2-2=0     │
    │  到达叶子，剩余0，返回True             │
    └─────────────────────────────────────────┘

时间复杂度：O(n)
空间复杂度：O(h)
*/
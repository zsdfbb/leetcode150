/*
LeetCode 427. 建立四叉树 (Construct Quad Tree)

题目描述：
给你一个 n × n 的二维网格 grid ，由 '0' (False) 和 '1' (True) 组成。
你的任务是构造一个四叉树来表示该网格。

四叉树的每个内部节点有 4 个子节点（topLeft, topRight, bottomLeft, bottomRight），
而叶节点表示 grid 中的一个区域，且该区域的所有值都相同。
如果一个区域内的值都相同，则该区域对应的叶节点 isLeaf = true，val 为该值；
否则 isLeaf = false，val 可以是任意值，其四个子节点分别对应区域的四个子区域。

返回这棵四叉树。

示例：
输入：grid = [[1,1,1,1,0,0,0,0],
              [1,1,1,1,0,0,0,0],
              [1,1,1,1,1,1,1,1],
              [1,1,1,1,1,1,1,1],
              [1,1,1,1,0,0,0,0],
              [1,1,1,1,0,0,0,0],
              [1,1,1,1,0,0,0,0],
              [1,1,1,1,0,0,0,0]]
输出：[[0,1],[1,1],[1,0],[0,0]]
解释：详见原题。

输入：grid = [[1,1],[1,1]]
输出：[[1,1]]
*/
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int val;
    int isLeaf;
    struct Node *topLeft, *topRight, *bottomLeft, *bottomRight;
};

static struct Node* create_node(int val, int isLeaf) {
    struct Node *n = malloc(sizeof(struct Node));
    n->val = val;
    n->isLeaf = isLeaf;
    n->topLeft = n->topRight = n->bottomLeft = n->bottomRight = NULL;
    return n;
}

static struct Node* build(int **grid, int r1, int c1, int r2, int c2) {
    int first = grid[r1][c1];
    int same = 1;
    for (int r = r1; r <= r2 && same; r++)
        for (int c = c1; c <= c2; c++)
            if (grid[r][c] != first) { same = 0; break; }

    if (same) return create_node(first, 1);

    int rm = (r1 + r2) / 2, cm = (c1 + c2) / 2;
    struct Node *tl = build(grid, r1, c1, rm, cm);
    struct Node *tr = build(grid, r1, cm + 1, rm, c2);
    struct Node *bl = build(grid, rm + 1, c1, r2, cm);
    struct Node *br = build(grid, rm + 1, cm + 1, r2, c2);

    struct Node *n = create_node(first, 0);
    n->topLeft = tl;
    n->topRight = tr;
    n->bottomLeft = bl;
    n->bottomRight = br;
    return n;
}

struct Node* construct(int **grid, int gridSize, int *gridColSize) {
    (void)gridColSize;
    return build(grid, 0, 0, gridSize - 1, gridSize - 1);
}

void free_quad(struct Node *n) {
    if (!n) return;
    free_quad(n->topLeft);
    free_quad(n->topRight);
    free_quad(n->bottomLeft);
    free_quad(n->bottomRight);
    free(n);
}

#define CHECK(cond) do { if (!(cond)) { printf("✗ FAIL: %s (line %d)\n", #cond, __LINE__); return 1; } } while (0)

/* 判断 n 是否是 (val, isLeaf) 的叶节点 */
static int is_leaf(struct Node *n, int val) {
    return n && n->isLeaf == 1 && n->val == val
           && n->topLeft == NULL && n->topRight == NULL
           && n->bottomLeft == NULL && n->bottomRight == NULL;
}

/* 判断 n 是否是非叶的内部节点（必须有四个非空子节点） */
static int is_internal(struct Node *n) {
    return n && n->isLeaf == 0
           && n->topLeft && n->topRight && n->bottomLeft && n->bottomRight;
}

int main(void) {
    /* 测试1：4×4 全相同 → 叶节点 [1,1] */
    int g1[4][4] = {{1,1,1,1},{1,1,1,1},{1,1,1,1},{1,1,1,1}};
    int *rows1[4] = {g1[0], g1[1], g1[2], g1[3]};
    struct Node *root = construct(rows1, 4, NULL);
    CHECK(is_leaf(root, 1));
    free_quad(root);
    printf("✓ 测试1通过: 4×4 全1 → 叶节点 [1,1]\n");

    /* 测试2：2×2 全1 */
    int g2[2][2] = {{1,1},{1,1}};
    int *rows2[2] = {g2[0], g2[1]};
    root = construct(rows2, 2, NULL);
    CHECK(is_leaf(root, 1));
    free_quad(root);
    printf("✓ 测试2通过: 2×2 全1 → 叶节点 [1,1]\n");

    /* 测试3：混合 [[0,1],[1,0]] → 内部节点 */
    int g3[2][2] = {{0,1},{1,0}};
    int *rows3[2] = {g3[0], g3[1]};
    root = construct(rows3, 2, NULL);
    CHECK(is_internal(root));
    free_quad(root);
    printf("✓ 测试3通过: [[0,1],[1,0]] → 内部节点\n");

    /* 测试4：1×1 */
    int g4[1][1] = {{0}};
    int *rows4[1] = {g4[0]};
    root = construct(rows4, 1, NULL);
    CHECK(is_leaf(root, 0));
    free_quad(root);
    printf("✓ 测试4通过: 1×1 单值 → 叶节点 [0,1]\n");

    /* 测试5：2×2 全0 */
    int g5[2][2] = {{0,0},{0,0}};
    int *rows5[2] = {g5[0], g5[1]};
    root = construct(rows5, 2, NULL);
    CHECK(is_leaf(root, 0));
    free_quad(root);
    printf("✓ 测试5通过: 2×2 全0 → 叶节点 [0,1]\n");

    /* 测试6：官方 8×8 大用例 → 根节点为内部节点 */
    int g6[8][8] = {
        {1,1,1,1,0,0,0,0},
        {1,1,1,1,0,0,0,0},
        {1,1,1,1,1,1,1,1},
        {1,1,1,1,1,1,1,1},
        {1,1,1,1,0,0,0,0},
        {1,1,1,1,0,0,0,0},
        {1,1,1,1,0,0,0,0},
        {1,1,1,1,0,0,0,0},
    };
    int *rows6[8] = {g6[0], g6[1], g6[2], g6[3], g6[4], g6[5], g6[6], g6[7]};
    root = construct(rows6, 8, NULL);
    CHECK(is_internal(root));
    free_quad(root);
    printf("✓ 测试6通过: 8×8 官方用例 → 内部根节点\n");

    printf("\n所有测试通过!\n");
    return 0;
}

/*
===== 思路讲解 =====

核心思想：
递归。对每个区域 (r1, c1, r2, c2) 检查是否所有值相同：
    • 相同 → 叶节点 (isLeaf=True, val=该值)
    • 不相同 → 内部节点 (isLeaf=False, val 任意)，
      把区域四等分，对四个子区域递归。

四等分：
    ┌──────────────────────────────────────────────┐
    │  (r1, c1) ── cm ── (r1, c2)                  │
    │     │  TL    │    TR  │                       │
    │   rm ──────────────── (rm, ?)                │
    │     │  BL    │    BR  │                       │
    │  (r2, c1) ──────── (r2, c2)                  │
    └──────────────────────────────────────────────┘
    rm = (r1 + r2) // 2,  cm = (c1 + c2) // 2

    topLeft     = (r1,   c1,   rm, cm)
    topRight    = (r1,   cm+1, rm, c2)
    bottomLeft  = (rm+1, c1,   r2, cm)
    bottomRight = (rm+1, cm+1, r2, c2)

图示（官方 8×8 用例）：

    ┌────────────────────┬────────────────────┐
    │ 1 1 1 1 │ 0 0 0 0 │  ← 不同 (1 vs 0)  │
    │ 1 1 1 1 │ 0 0 0 0 │                    │
    ├─────────┼─────────┤                    │
    │ 1 1 1 1 │ 1 1 1 1 │  ← 又相同 (1)     │
    │ 1 1 1 1 │ 1 1 1 1 │                    │
    ├─────────┴─────────┤                    │
    │ 1 1 1 1 │ 0 0 0 0 │  ← 又不同 (1 vs 0) │
    │ 1 1 1 1 │ 0 0 0 0 │                    │
    │ 1 1 1 1 │ 0 0 0 0 │                    │
    │ 1 1 1 1 │ 0 0 0 0 │                    │
    └────────────────────┴────────────────────┘

    根节点（8×8）→ 内部节点，4 个子节点继续递归：
      • TL (4×4 全1)        → 叶 [1,1]
      • TR 上半 (2×4 全0)、下半 (2×4 全1) 不同 → 内部
      • BL (4×4 左全1右全0)  → 内部
      • BR (4×4 全0)        → 叶 [0,1]

时间复杂度：O(n² × log n)
    每个区域最多遍历一次所有格子,递归深度 O(log n)。
空间复杂度：O(log n) — 递归栈
*/
// LeetCode 427. 建立四叉树 (Construct Quad Tree)
//
// 题目描述：
// 给你一个 n × n 的二维网格 grid ，由 '0' (False) 和 '1' (True) 组成。
// 你的任务是构造一个四叉树来表示该网格。
//
// 四叉树的每个内部节点有 4 个子节点（topLeft, topRight, bottomLeft, bottomRight），
// 而叶节点表示 grid 中的一个区域，且该区域的所有值都相同。
// 如果一个区域内的值都相同，则该区域对应的叶节点 isLeaf = true，val 为该值；
// 否则 isLeaf = false，val 可以是任意值，其四个子节点分别对应区域的四个子区域。
//
// 返回这棵四叉树。
//
// 示例：
// 输入：grid = [[1,1,1,1,0,0,0,0],
//               [1,1,1,1,0,0,0,0],
//               [1,1,1,1,1,1,1,1],
//               [1,1,1,1,1,1,1,1],
//               [1,1,1,1,0,0,0,0],
//               [1,1,1,1,0,0,0,0],
//               [1,1,1,1,0,0,0,0],
//               [1,1,1,1,0,0,0,0]]
// 输出：[[0,1],[1,1],[1,0],[0,0]]
// 解释：详见原题。
//
// 输入：grid = [[1,1],[1,1]]
// 输出：[[1,1]]

#[derive(Debug)]
pub struct Node {
    pub val: i32,
    pub is_leaf: bool,
    pub top_left: Option<Box<Node>>,
    pub top_right: Option<Box<Node>>,
    pub bottom_left: Option<Box<Node>>,
    pub bottom_right: Option<Box<Node>>,
}

impl Node {
    fn leaf(val: i32) -> Self {
        Node {
            val,
            is_leaf: true,
            top_left: None,
            top_right: None,
            bottom_left: None,
            bottom_right: None,
        }
    }
}

struct Solution;

impl Solution {
    pub fn construct(grid: Vec<Vec<i32>>) -> Option<Box<Node>> {
        let n = grid.len();
        Solution::build(&grid, 0, 0, n - 1, n - 1)
    }

    fn build(grid: &[Vec<i32>], r1: usize, c1: usize, r2: usize, c2: usize) -> Option<Box<Node>> {
        let first = grid[r1][c1];
        let mut same = true;
        'outer: for r in r1..=r2 {
            for c in c1..=c2 {
                if grid[r][c] != first {
                    same = false;
                    break 'outer;
                }
            }
        }

        if same {
            return Some(Box::new(Node::leaf(first)));
        }

        let rm = (r1 + r2) / 2;
        let cm = (c1 + c2) / 2;
        let tl = Solution::build(grid, r1, c1, rm, cm).unwrap();
        let tr = Solution::build(grid, r1, cm + 1, rm, c2).unwrap();
        let bl = Solution::build(grid, rm + 1, c1, r2, cm).unwrap();
        let br = Solution::build(grid, rm + 1, cm + 1, r2, c2).unwrap();

        Some(Box::new(Node {
            val: first,
            is_leaf: false,
            top_left: Some(tl),
            top_right: Some(tr),
            bottom_left: Some(bl),
            bottom_right: Some(br),
        }))
    }
}

fn is_leaf(n: &Option<Box<Node>>, val: i32) -> bool {
    match n {
        Some(node) => {
            node.is_leaf
                && node.val == val
                && node.top_left.is_none()
                && node.top_right.is_none()
                && node.bottom_left.is_none()
                && node.bottom_right.is_none()
        }
        None => false,
    }
}

fn is_internal(n: &Option<Box<Node>>) -> bool {
    match n {
        Some(node) => {
            !node.is_leaf
                && node.top_left.is_some()
                && node.top_right.is_some()
                && node.bottom_left.is_some()
                && node.bottom_right.is_some()
        }
        None => false,
    }
}

fn main() {
    // 测试1：4×4 全相同 → 叶节点 [1,1]
    let grid1 = vec![
        vec![1, 1, 1, 1],
        vec![1, 1, 1, 1],
        vec![1, 1, 1, 1],
        vec![1, 1, 1, 1],
    ];
    let root = Solution::construct(grid1);
    assert!(is_leaf(&root, 1));
    println!("✓ 测试1通过: 4×4 全1 → 叶节点 [1,1]");

    // 测试2：2×2 全1
    let grid2 = vec![vec![1, 1], vec![1, 1]];
    let root = Solution::construct(grid2);
    assert!(is_leaf(&root, 1));
    println!("✓ 测试2通过: 2×2 全1 → 叶节点 [1,1]");

    // 测试3：混合 [[0,1],[1,0]] → 内部节点
    let grid3 = vec![vec![0, 1], vec![1, 0]];
    let root = Solution::construct(grid3);
    assert!(is_internal(&root));
    println!("✓ 测试3通过: [[0,1],[1,0]] → 内部节点");

    // 测试4：1×1
    let grid4 = vec![vec![0]];
    let root = Solution::construct(grid4);
    assert!(is_leaf(&root, 0));
    println!("✓ 测试4通过: 1×1 单值 → 叶节点 [0,1]");

    // 测试5：2×2 全0
    let grid5 = vec![vec![0, 0], vec![0, 0]];
    let root = Solution::construct(grid5);
    assert!(is_leaf(&root, 0));
    println!("✓ 测试5通过: 2×2 全0 → 叶节点 [0,1]");

    // 测试6：官方 8×8 大用例 → 内部根节点
    let grid6 = vec![
        vec![1, 1, 1, 1, 0, 0, 0, 0],
        vec![1, 1, 1, 1, 0, 0, 0, 0],
        vec![1, 1, 1, 1, 1, 1, 1, 1],
        vec![1, 1, 1, 1, 1, 1, 1, 1],
        vec![1, 1, 1, 1, 0, 0, 0, 0],
        vec![1, 1, 1, 1, 0, 0, 0, 0],
        vec![1, 1, 1, 1, 0, 0, 0, 0],
        vec![1, 1, 1, 1, 0, 0, 0, 0],
    ];
    let root = Solution::construct(grid6);
    assert!(is_internal(&root));
    println!("✓ 测试6通过: 8×8 官方用例 → 内部根节点");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 递归。对每个区域 (r1, c1, r2, c2) 检查是否所有值相同：
//     • 相同 → 叶节点 (isLeaf=True, val=该值)
//     • 不相同 → 内部节点 (isLeaf=False, val 任意)，
//       把区域四等分，对四个子区域递归。
//
// 四等分：
//     ┌──────────────────────────────────────────────┐
//     │  (r1, c1) ── cm ── (r1, c2)                  │
//     │     │  TL    │    TR  │                       │
//     │   rm ──────────────── (rm, ?)                │
//     │     │  BL    │    BR  │                       │
//     │  (r2, c1) ──────── (r2, c2)                  │
//     └──────────────────────────────────────────────┘
//     rm = (r1 + r2) // 2,  cm = (c1 + c2) // 2
//
//     topLeft     = (r1,   c1,   rm, cm)
//     topRight    = (r1,   cm+1, rm, c2)
//     bottomLeft  = (rm+1, c1,   r2, cm)
//     bottomRight = (rm+1, cm+1, r2, c2)
//
// 图示（官方 8×8 用例）：
//
//     ┌────────────────────┬────────────────────┐
//     │ 1 1 1 1 │ 0 0 0 0 │  ← 不同 (1 vs 0)  │
//     │ 1 1 1 1 │ 0 0 0 0 │                    │
//     ├─────────┼─────────┤                    │
//     │ 1 1 1 1 │ 1 1 1 1 │  ← 又相同 (1)     │
//     │ 1 1 1 1 │ 1 1 1 1 │                    │
//     ├─────────┴─────────┤                    │
//     │ 1 1 1 1 │ 0 0 0 0 │  ← 又不同 (1 vs 0) │
//     │ 1 1 1 1 │ 0 0 0 0 │                    │
//     │ 1 1 1 1 │ 0 0 0 0 │                    │
//     │ 1 1 1 1 │ 0 0 0 0 │                    │
//     └────────────────────┴────────────────────┘
//
//     根节点（8×8）→ 内部节点，4 个子节点继续递归：
//       • TL (4×4 全1)        → 叶 [1,1]
//       • TR 上半 (2×4 全0)、下半 (2×4 全1) 不同 → 内部
//       • BL (4×4 左全1右全0)  → 内部
//       • BR (4×4 全0)        → 叶 [0,1]
//
// 时间复杂度：O(n² × log n)
//     每个区域最多遍历一次所有格子,递归深度 O(log n)。
// 空间复杂度：O(log n) — 递归栈
// LeetCode 124. 二叉树中的最大路径和 (Binary Tree Maximum Path Sum)
//
// 题目描述：
// 给你一个二叉树的根节点 root，返回其最大路径和。
// 路径被定义为一条从树中任意节点出发，沿父节点-子节点连接，达到任意节点的序列。
//
// 示例：
// 输入：root = [1,2,3]
// 输出：6

use std::rc::Rc;
use std::cell::RefCell;

#[derive(Debug, PartialEq, Eq)]
pub struct TreeNode {
    pub val: i32,
    pub left: Option<Rc<RefCell<TreeNode>>>,
    pub right: Option<Rc<RefCell<TreeNode>>>,
}

impl TreeNode {
    #[inline]
    pub fn new(val: i32) -> Self {
        TreeNode { val, left: None, right: None }
    }
}

struct Solution;

impl Solution {
    pub fn max_path_sum(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut best = i32::MIN;

        // dfs 返回以当前节点为端点的最大单边贡献（非负），同时更新全局最大路径和
        fn dfs(node: Option<Rc<RefCell<TreeNode>>>, best: &mut i32) -> i32 {
            let node = match node {
                None => return 0,
                Some(n) => n,
            };
            let n = node.borrow();
            let left = dfs(n.left.clone(), best).max(0);
            let right = dfs(n.right.clone(), best).max(0);
            // 以当前节点为拐点的最大路径
            *best = (*best).max(n.val + left + right);
            // 向上返回单边最大贡献
            n.val + left.max(right)
        }

        dfs(root, &mut best);
        best
    }
}

fn main() {
    // 用例1: root = [1,2,3]
    let n2 = Rc::new(RefCell::new(TreeNode::new(2)));
    let n3 = Rc::new(RefCell::new(TreeNode::new(3)));
    let mut n1 = TreeNode::new(1);
    n1.left = Some(n2);
    n1.right = Some(n3);
    assert_eq!(Solution::max_path_sum(Some(Rc::new(RefCell::new(n1)))), 6);
    println!("✓ 测试1通过");

    // 用例2: root = [-10,9,20,null,null,15,7]
    let n15 = Rc::new(RefCell::new(TreeNode::new(15)));
    let n7 = Rc::new(RefCell::new(TreeNode::new(7)));
    let mut n20 = TreeNode::new(20);
    n20.left = Some(n15);
    n20.right = Some(n7);
    let n9 = Rc::new(RefCell::new(TreeNode::new(9)));
    let mut n_10 = TreeNode::new(-10);
    n_10.left = Some(n9);
    n_10.right = Some(Rc::new(RefCell::new(n20)));
    assert_eq!(Solution::max_path_sum(Some(Rc::new(RefCell::new(n_10)))), 42);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// DFS 返回以当前节点为端点的最大路径和，同时更新全局最大路径和。
//
// 核心思想：
// 对于每个节点，我们计算：
//   1. 以此节点为"拐点"（路径经过它向左右两边延伸）的最大路径和 = node.val + max(左增益,0) + max(右增益,0)
//       用它更新全局答案。
//   2. 向上返回"以该节点为端点的最大单边贡献" = node.val + max(max(左增益,0), max(右增益,0))
//       供父节点拼接路径使用。
//
// 右增益、左增益为负时取 0（即可以选择不从那边走）。
//
// 图示（用例 [-10,9,20,null,null,15,7]）：
//     -10
//     /  \
//    9   20
//       /  \
//      15   7
//
//     ┌─────────────────────────────────────────┐
//     │  节点15: 单边增益=15, 拐点路径=15       │
//     │  节点7 : 单边增益=7,  拐点路径=7        │
//     │  节点20: 单边增益=20+max(15,7)=35       │
//     │          拐点路径=20+15+7=42 → 答案 42 │
//     │  节点9 : 单边增益=9                     │
//     │  节点-10:单边增益=-10+max(9,35)=25      │
//     │  (拐点路径=-10+9+35=34 < 42)           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)，h 是树高（递归深度）
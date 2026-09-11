// LeetCode 104. 二叉树的最大深度 (Maximum Depth of Binary Tree)
//
// 题目描述：
// 给定一个二叉树 root，返回其最大深度。最大深度是从根节点到最远叶子节点的最长路径上的节点数。
//
// 示例：
// 输入：root = [3,9,20,null,null,15,7]
// 输出：3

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
    pub fn max_depth(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        match root {
            None => 0,
            Some(node) => {
                let node = node.borrow();
                1 + Self::max_depth(node.left.clone()).max(Self::max_depth(node.right.clone()))
            }
        }
    }
}

fn main() {
    // 建树: root = [3,9,20,null,null,15,7]
    let node7 = Rc::new(RefCell::new(TreeNode::new(7)));
    let node15 = Rc::new(RefCell::new(TreeNode::new(15)));
    let mut n20 = TreeNode::new(20);
    n20.left = Some(node15);
    n20.right = Some(node7);
    let node9 = Rc::new(RefCell::new(TreeNode::new(9)));
    let mut n3 = TreeNode::new(3);
    n3.left = Some(node9);
    n3.right = Some(Rc::new(RefCell::new(n20)));
    let root = Some(Rc::new(RefCell::new(n3)));

    assert_eq!(Solution::max_depth(root), 3);
    println!("✓ 测试1通过");

    assert_eq!(Solution::max_depth(None), 0);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 递归，深度 = 1 + max(左子树深度, 右子树深度)
//
// 图示：
//
//          3
//         / \
//        9  20
//           / \
//          15  7
//
//     ┌─────────────────────────────────────────┐
//     │  depth(3) = 1 + max(depth(9), depth(20))│
//     │  depth(9) = 1 + max(0, 0) = 1          │
//     │  depth(20) = 1 + max(depth(15), depth(7))│
//     │  depth(15) = 1                          │
//     │  depth(7) = 1                           │
//     │  depth(20) = 2                          │
//     │  depth(3) = 3                           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)，h是树高
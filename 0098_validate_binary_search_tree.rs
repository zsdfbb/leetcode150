// LeetCode 98. 验证二叉搜索树 (Validate Binary Search Tree)
//
// 题目描述：
// 给你一个二叉树的根节点 root，判断其是否是一个有效的二叉搜索树。
//
// 示例：
// 输入：root = [2,1,3]
// 输出：true

use std::cell::RefCell;
use std::rc::Rc;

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
    pub fn is_valid_bst(root: Option<Rc<RefCell<TreeNode>>>) -> bool {
        Self::validate(root.as_ref(), i64::MIN, i64::MAX)
    }

    fn validate(
        node: Option<&Rc<RefCell<TreeNode>>>,
        low: i64,
        high: i64,
    ) -> bool {
        match node {
            None => true,
            Some(rc) => {
                let n = rc.borrow();
                if (n.val as i64) <= low || (n.val as i64) >= high {
                    return false;
                }
                Self::validate(n.left.as_ref(), low, n.val as i64)
                    && Self::validate(n.right.as_ref(), n.val as i64, high)
            }
        }
    }
}

fn main() {
    // root = [2,1,3]
    let n1 = Rc::new(RefCell::new(TreeNode::new(1)));
    let n3 = Rc::new(RefCell::new(TreeNode::new(3)));
    let mut n2 = TreeNode::new(2);
    n2.left = Some(n1);
    n2.right = Some(n3);
    let root = Some(Rc::new(RefCell::new(n2)));
    assert_eq!(Solution::is_valid_bst(root), true);
    println!("✓ 测试1通过: [2,1,3] -> true");

    // root = [5,1,4,null,null,3,6]
    let t3 = Rc::new(RefCell::new(TreeNode::new(3)));
    let t6 = Rc::new(RefCell::new(TreeNode::new(6)));
    let mut t4 = TreeNode::new(4);
    t4.left = Some(t3);
    t4.right = Some(t6);
    let t1 = Rc::new(RefCell::new(TreeNode::new(1)));
    let mut t5 = TreeNode::new(5);
    t5.left = Some(t1);
    t5.right = Some(Rc::new(RefCell::new(t4)));
    let root = Some(Rc::new(RefCell::new(t5)));
    assert_eq!(Solution::is_valid_bst(root), false);
    println!("✓ 测试2通过: [5,1,4,null,null,3,6] -> false");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 递归验证每个节点是否在有效范围内。
//
// 图示：
//
//     [2, 1, 3]
//
//          2
//         / \
//        1   3
//
//     ┌─────────────────────────────────────────┐
//     │  验证节点 2: 范围 (-∞, ∞) ✓           │
//     │  验证节点 1: 范围 (-∞, 2) ✓           │
//     │  验证节点 3: 范围 (2, ∞) ✓            │
//     │  结果: true                             │
//     └─────────────────────────────────────────┘
//
//     反例:
//          5
//         / \
//        1   4
//           / \
//          3   6
//
//     ┌─────────────────────────────────────────┐
//     │  节点 4: 范围 (5, ∞) ✓                │
//     │  节点 3: 范围 (5, 4) ✗ (3<5不满足)   │
//     │  结果: false                            │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)
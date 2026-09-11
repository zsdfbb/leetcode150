// LeetCode 222. 完全二叉树的节点个数 (Count Complete Tree Nodes)
//
// 题目描述：
// 给你一棵完全二叉树的根节点 root，求出该树的节点个数。
//
// 示例：
// 输入：root = [1,2,3,4,5,6]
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
    fn get_depth(node: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut depth = 0;
        let mut cur = node;
        while let Some(n) = cur {
            depth += 1;
            cur = n.borrow().left.clone();
        }
        depth
    }

    pub fn count_nodes(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        match root {
            None => 0,
            Some(node) => {
                let node = node.borrow();
                let left_depth = Self::get_depth(node.left.clone());
                let right_depth = Self::get_depth(node.right.clone());

                if left_depth == right_depth {
                    // 左子树是满二叉树，节点数 = 2^left_depth，再递归数右子树
                    (1 << left_depth) + Self::count_nodes(node.right.clone())
                } else {
                    // 右子树是满二叉树，节点数 = 2^right_depth，再递归数左子树
                    (1 << right_depth) + Self::count_nodes(node.left.clone())
                }
            }
        }
    }
}

fn main() {
    // 建树: [1,2,3,4,5,6]
    fn node(v: i32) -> Rc<RefCell<TreeNode>> {
        Rc::new(RefCell::new(TreeNode::new(v)))
    }
    let n2 = node(2);
    let n3 = node(3);
    let n4 = node(4);
    let n5 = node(5);
    let n6 = node(6);
    n2.borrow_mut().left = Some(n4);
    n2.borrow_mut().right = Some(n5);
    n3.borrow_mut().left = Some(n6);
    let n1 = node(1);
    n1.borrow_mut().left = Some(n2);
    n1.borrow_mut().right = Some(n3);

    assert_eq!(Solution::count_nodes(Some(n1)), 6);
    println!("✓ 测试1通过");

    assert_eq!(Solution::count_nodes(None), 0);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 利用完全二叉树性质，比较左右子树深度。若相等则左子树是满二叉树。
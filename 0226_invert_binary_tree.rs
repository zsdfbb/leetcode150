// LeetCode 226. 翻转二叉树 (Invert Binary Tree)
//
// 题目描述：
// 给你一棵二叉树的根节点 root，翻转这棵二叉树，并返回其根节点。
//
// 示例：
// 输入：root = [4,2,7,1,3,6,9]
// 输出：[4,7,2,9,6,3,1]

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
    pub fn invert_tree(root: Option<Rc<RefCell<TreeNode>>>) -> Option<Rc<RefCell<TreeNode>>> {
        if let Some(node) = root {
            let left = node.borrow().left.clone();
            let right = node.borrow().right.clone();
            node.borrow_mut().left = right;
            node.borrow_mut().right = left;

            let l = node.borrow().left.clone();
            let r = node.borrow().right.clone();
            Self::invert_tree(l);
            Self::invert_tree(r);

            Some(node)
        } else {
            None
        }
    }
}

fn main() {
    // 建树: root = [4,2,7,1,3,6,9]
    fn node(v: i32) -> Rc<RefCell<TreeNode>> {
        Rc::new(RefCell::new(TreeNode::new(v)))
    }
    let n1 = node(1);
    let n3 = node(3);
    let n2 = node(2);
    n2.borrow_mut().left = Some(n1);
    n2.borrow_mut().right = Some(n3);
    let n6 = node(6);
    let n9 = node(9);
    let n7 = node(7);
    n7.borrow_mut().left = Some(n6);
    n7.borrow_mut().right = Some(n9);
    let n4 = node(4);
    n4.borrow_mut().left = Some(n2);
    n4.borrow_mut().right = Some(n7);

    let root = Solution::invert_tree(Some(n4)).unwrap();
    assert_eq!(root.borrow().val, 4);
    assert_eq!(root.borrow().left.as_ref().unwrap().borrow().val, 7);
    assert_eq!(root.borrow().right.as_ref().unwrap().borrow().val, 2);
    println!("✓ 测试通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 递归交换每个节点的左右子树。
//
// 图示：
//
//     原始:           翻转后:
//        4               4
//       / \             / \
//      2   7           7   2
//     / \ / \         / \ / \
//    1  3 6  9       9  6 3  1
//
//     ┌─────────────────────────────────────────┐
//     │  交换 root.left 和 root.right          │
//     │  递归处理子树                           │
//     │                                          │
//     │  步骤:                                  │
//     │  1. 交换 4 的左右 → (7, 2)            │
//     │  2. 交换 7 的左右 → (9, 6)            │
//     │  3. 交换 2 的左右 → (3, 1)            │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)
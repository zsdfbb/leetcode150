// LeetCode 101. 对称二叉树 (Symmetric Tree)
//
// 题目描述：
// 给你一个二叉树的根节点 root，检查它是否轴对称。
//
// 示例：
// 输入：root = [1,2,2,3,4,4,3]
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
    pub fn is_symmetric(root: Option<Rc<RefCell<TreeNode>>>) -> bool {
        match root {
            None => true,
            Some(rc) => {
                let node = rc.borrow();
                Self::is_mirror(node.left.clone(), node.right.clone())
            }
        }
    }

    fn is_mirror(
        t1: Option<Rc<RefCell<TreeNode>>>,
        t2: Option<Rc<RefCell<TreeNode>>>,
    ) -> bool {
        match (t1, t2) {
            (None, None) => true,
            (Some(a), Some(b)) => {
                let a = a.borrow();
                let b = b.borrow();
                a.val == b.val
                    && Self::is_mirror(a.left.clone(), b.right.clone())
                    && Self::is_mirror(a.right.clone(), b.left.clone())
            }
            _ => false,
        }
    }
}

fn node(val: i32) -> Rc<RefCell<TreeNode>> {
    Rc::new(RefCell::new(TreeNode::new(val)))
}

fn main() {
    // root = [1,2,2,3,4,4,3]
    let n3l = node(3);
    let n4l = node(4);
    let mut n2l = TreeNode::new(2);
    n2l.left = Some(n3l);
    n2l.right = Some(n4l);
    let n4r = node(4);
    let n3r = node(3);
    let mut n2r = TreeNode::new(2);
    n2r.left = Some(n4r);
    n2r.right = Some(n3r);
    let mut n1 = TreeNode::new(1);
    n1.left = Some(Rc::new(RefCell::new(n2l)));
    n1.right = Some(Rc::new(RefCell::new(n2r)));
    assert!(Solution::is_symmetric(Some(Rc::new(RefCell::new(n1)))));
    println!("✓ 测试1通过: [1,2,2,3,4,4,3] -> true");

    // root = [1,2,2,null,3,null,3]
    let m3l = node(3);
    let mut m2l = TreeNode::new(2);
    m2l.right = Some(m3l);
    let m3r = node(3);
    let mut m2r = TreeNode::new(2);
    m2r.right = Some(m3r);
    let mut m1 = TreeNode::new(1);
    m1.left = Some(Rc::new(RefCell::new(m2l)));
    m1.right = Some(Rc::new(RefCell::new(m2r)));
    assert!(!Solution::is_symmetric(Some(Rc::new(RefCell::new(m1)))));
    println!("✓ 测试2通过: [1,2,2,null,3,null,3] -> false");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 递归判断两棵树是否镜像对称。
//
// 图示：
//
//     [1,2,2,3,4,4,3]
//
//          1
//         / \
//        2   2
//       / \ / \
//      3  4 4  3
//
//     ┌─────────────────────────────────────────┐
//     │  比较: left=2 与 right=2 (镜像)        │
//     │                                          │
//     │  left.left (3) vs right.right (3) ✓    │
//     │  left.right (4) vs right.left (4) ✓    │
//     │                                          │
//     │  结果: 对称                             │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)，h是树高
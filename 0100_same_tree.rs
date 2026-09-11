// LeetCode 100. 相同的树 (Same Tree)
//
// 题目描述：
// 给你两棵二叉树的根节点 p 和 q，编写一个函数来检验这两棵树是否相同。
// 如果两个树在结构相同，并且节点具有相同的值，则认为它们是相同的。
//
// 示例：
// 输入：p = [1,2,3], q = [1,2,3]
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
    pub fn is_same_tree(
        p: Option<Rc<RefCell<TreeNode>>>,
        q: Option<Rc<RefCell<TreeNode>>>,
    ) -> bool {
        match (p, q) {
            (None, None) => true,
            (Some(p), Some(q)) => {
                let p = p.borrow();
                let q = q.borrow();
                p.val == q.val
                    && Self::is_same_tree(p.left.clone(), q.left.clone())
                    && Self::is_same_tree(p.right.clone(), q.right.clone())
            }
            _ => false,
        }
    }
}

fn node(val: i32) -> Rc<RefCell<TreeNode>> {
    Rc::new(RefCell::new(TreeNode::new(val)))
}

fn main() {
    // 测试1: p = [1,2,3], q = [1,2,3]
    let p2 = node(2);
    let p3 = node(3);
    let mut p1 = TreeNode::new(1);
    p1.left = Some(p2);
    p1.right = Some(p3);
    let q2 = node(2);
    let q3 = node(3);
    let mut q1 = TreeNode::new(1);
    q1.left = Some(q2);
    q1.right = Some(q3);
    assert!(Solution::is_same_tree(Some(Rc::new(RefCell::new(p1))), Some(Rc::new(RefCell::new(q1)))));
    println!("✓ 测试1通过: 相同树");

    // 测试2: p = [1,2], q = [1,null,2]
    let p2 = node(2);
    let mut p1 = TreeNode::new(1);
    p1.left = Some(p2);
    let q2 = node(2);
    let mut q1 = TreeNode::new(1);
    q1.right = Some(q2);
    assert!(!Solution::is_same_tree(Some(Rc::new(RefCell::new(p1))), Some(Rc::new(RefCell::new(q1)))));
    println!("✓ 测试2通过: 不同结构");

    // 测试3: p = [1,2,1], q = [1,1,2]
    let p2 = node(2);
    let p1r = node(1);
    let mut p1 = TreeNode::new(1);
    p1.left = Some(p2);
    p1.right = Some(p1r);
    let q1l = node(1);
    let q2 = node(2);
    let mut q1 = TreeNode::new(1);
    q1.left = Some(q1l);
    q1.right = Some(q2);
    assert!(!Solution::is_same_tree(Some(Rc::new(RefCell::new(p1))), Some(Rc::new(RefCell::new(q1)))));
    println!("✓ 测试3通过: 不同值");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 递归比较。两个树相同当且仅当：根节点值相同，且左右子树分别相同。
//
// 图示：
//
//     p:     1        q:     1
//           / \             / \
//          2   3           2   3
//
//     ┌─────────────────────────────────────────┐
//     │  比较 p.val=1 和 q.val=1 → 相同        │
//     │                                          │
//     │  比较 p.left(2) 和 q.left(2)           │
//     │  比较 p.right(3) 和 q.right(3)         │
//     │                                          │
//     │  所有节点都相同 → True                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)
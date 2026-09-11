// LeetCode 236. 二叉树的最近公共祖先 (Lowest Common Ancestor of a Binary Tree)
//
// 题目描述：
// 给定一个二叉树，找到该树中两个指定节点 p 和 q 的最近公共祖先。
//
// 示例：
// 输入：root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 1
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
    pub fn lowest_common_ancestor(
        root: Option<Rc<RefCell<TreeNode>>>,
        p: Option<Rc<RefCell<TreeNode>>>,
        q: Option<Rc<RefCell<TreeNode>>>,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        let Some(node) = root else {
            return None;
        };
        if Rc::ptr_eq(&node, p.as_ref().unwrap()) || Rc::ptr_eq(&node, q.as_ref().unwrap()) {
            return Some(node.clone());
        }

        let left = Self::lowest_common_ancestor(node.borrow().left.clone(), p.clone(), q.clone());
        let right = Self::lowest_common_ancestor(node.borrow().right.clone(), p, q);

        if left.is_some() && right.is_some() {
            return Some(node);
        }
        left.or(right)
    }
}

fn main() {
    // 建树: root = [3,5,1,6,2,0,8,null,null,7,4]
    let n7 = Rc::new(RefCell::new(TreeNode::new(7)));
    let n4 = Rc::new(RefCell::new(TreeNode::new(4)));
    let n2 = Rc::new(RefCell::new(TreeNode::new(2)));
    n2.borrow_mut().left = Some(n7.clone());
    n2.borrow_mut().right = Some(n4.clone());
    let n6 = Rc::new(RefCell::new(TreeNode::new(6)));
    let n5 = Rc::new(RefCell::new(TreeNode::new(5)));
    n5.borrow_mut().left = Some(n6.clone());
    n5.borrow_mut().right = Some(n2.clone());
    let n0 = Rc::new(RefCell::new(TreeNode::new(0)));
    let n8 = Rc::new(RefCell::new(TreeNode::new(8)));
    let n1 = Rc::new(RefCell::new(TreeNode::new(1)));
    n1.borrow_mut().left = Some(n0.clone());
    n1.borrow_mut().right = Some(n8.clone());
    let n3 = Rc::new(RefCell::new(TreeNode::new(3)));
    n3.borrow_mut().left = Some(n5.clone());
    n3.borrow_mut().right = Some(n1.clone());

    let p = Some(n5.clone());  // 5
    let q = Some(n1.clone());  // 1
    let lca = Solution::lowest_common_ancestor(Some(n3.clone()), p, q);
    assert_eq!(lca.as_ref().unwrap().borrow().val, 3);
    println!("✓ 测试1通过: LCA(5,1) == 3");

    // 测试2: LCA(6,4) == 5 (p 是另一个节点的父节点)
    let lca = Solution::lowest_common_ancestor(Some(n3.clone()), Some(n6.clone()), Some(n4.clone()));
    assert_eq!(lca.as_ref().unwrap().borrow().val, 5);
    println!("✓ 测试2通过: LCA(6,4) == 5");

    // 测试3: LCA(5,4) == 5 (p 自身就是祖先)
    let lca = Solution::lowest_common_ancestor(Some(n3.clone()), Some(n5.clone()), Some(n4.clone()));
    assert_eq!(lca.as_ref().unwrap().borrow().val, 5);
    println!("✓ 测试3通过: LCA(5,4) == 5");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 递归。如果当前节点是 p 或 q，返回当前节点。如果左右子树各找到一个，当前节点就是 LCA。
//
// 图示：
//
//          3
//         / \
//        5   1
//       / \ / \
//      6  2 0  8
//        / \
//       7   4
//
//     ┌─────────────────────────────────────────┐
//     │  找 p=5, q=1 的 LCA:                   │
//     │                                          │
//     │  在节点 3:                              │
//     │  左子树找到 5                           │
//     │  右子树找到 1                           │
//     │  两侧都找到 → LCA = 3                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)
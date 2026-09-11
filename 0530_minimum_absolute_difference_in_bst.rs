// LeetCode 530. 二叉搜索树的最小绝对差 (Minimum Absolute Difference in BST)
//
// 题目描述：
// 给你一个二叉搜索树的根节点 root，返回树中任意两不同节点值之间的最小差值。
//
// 示例：
// 输入：root = [4,2,6,1,3]
// 输出：1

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

fn inorder(node: &Option<Rc<RefCell<TreeNode>>>, prev: &mut Option<i32>, min_diff: &mut i32) {
    if let Some(n) = node {
        let b = n.borrow();
        inorder(&b.left, prev, min_diff);
        if let Some(p) = *prev {
            *min_diff = (*min_diff).min(b.val - p);
        }
        *prev = Some(b.val);
        inorder(&b.right, prev, min_diff);
    }
}

impl Solution {
    pub fn get_minimum_difference(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let mut prev = None;
        let mut min_diff = i32::MAX;
        inorder(&root, &mut prev, &mut min_diff);
        min_diff
    }
}

fn main() {
    // 测试1: root = [4,2,6,1,3] → 1
    let n1 = Rc::new(RefCell::new(TreeNode::new(1)));
    let n3 = Rc::new(RefCell::new(TreeNode::new(3)));
    let mut n2 = TreeNode::new(2);
    n2.left = Some(n1);
    n2.right = Some(n3);
    let mut n4 = TreeNode::new(4);
    n4.left = Some(Rc::new(RefCell::new(n2)));
    n4.right = Some(Rc::new(RefCell::new(TreeNode::new(6))));
    let root = Some(Rc::new(RefCell::new(n4)));
    assert_eq!(Solution::get_minimum_difference(root), 1);
    println!("✓ 测试1通过");

    // 测试2: root = [1,0,48,null,null,12,49] → 1
    let t12 = Rc::new(RefCell::new(TreeNode::new(12)));
    let t49 = Rc::new(RefCell::new(TreeNode::new(49)));
    let mut t48 = TreeNode::new(48);
    t48.left = Some(t12);
    t48.right = Some(t49);
    let mut t1 = TreeNode::new(1);
    t1.left = Some(Rc::new(RefCell::new(TreeNode::new(0))));
    t1.right = Some(Rc::new(RefCell::new(t48)));
    let root = Some(Rc::new(RefCell::new(t1)));
    assert_eq!(Solution::get_minimum_difference(root), 1);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 中序遍历BST，相邻节点差值的最小值即为答案。
// （BST 中序遍历得到升序序列，任意两节点的最小差必然出现在相邻元素之间。）
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)，h是树高
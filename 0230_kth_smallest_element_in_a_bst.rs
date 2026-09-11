// LeetCode 230. 二叉搜索树中第K小的元素 (Kth Smallest Element in a BST)
//
// 题目描述：
// 给定一个二叉搜索树的根节点 root 和一个整数 k，请设计一个算法查找其中第 k 小的元素。
//
// 示例：
// 输入：root = [3,1,4,null,2], k = 1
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

impl Solution {
    pub fn kth_smallest(root: Option<Rc<RefCell<TreeNode>>>, mut k: i32) -> i32 {
        let mut stack: Vec<Rc<RefCell<TreeNode>>> = Vec::new();
        let mut cur = root;

        while !stack.is_empty() || cur.is_some() {
            while let Some(node) = cur {
                cur = node.borrow().left.clone();
                stack.push(node);
            }
            if let Some(node) = stack.pop() {
                k -= 1;
                if k == 0 {
                    return node.borrow().val;
                }
                cur = node.borrow().right.clone();
            }
        }
        -1
    }
}

fn main() {
    // 建树: root = [3,1,4,null,2]
    let n2 = Rc::new(RefCell::new(TreeNode::new(2)));
    let n1 = Rc::new(RefCell::new(TreeNode::new(1)));
    n1.borrow_mut().right = Some(n2);
    let n4 = Rc::new(RefCell::new(TreeNode::new(4)));
    let n3 = Rc::new(RefCell::new(TreeNode::new(3)));
    n3.borrow_mut().left = Some(n1);
    n3.borrow_mut().right = Some(n4);

    assert_eq!(Solution::kth_smallest(Some(n3), 1), 1);
    println!("✓ 测试1通过");

    // 建树: root = [5,3,6,2,4,null,null,1]
    let leaf1 = Rc::new(RefCell::new(TreeNode::new(1)));
    let m2 = Rc::new(RefCell::new(TreeNode::new(2)));
    m2.borrow_mut().left = Some(leaf1);
    let m4 = Rc::new(RefCell::new(TreeNode::new(4)));
    let m3 = Rc::new(RefCell::new(TreeNode::new(3)));
    m3.borrow_mut().left = Some(m2);
    m3.borrow_mut().right = Some(m4);
    let m6 = Rc::new(RefCell::new(TreeNode::new(6)));
    let m5 = Rc::new(RefCell::new(TreeNode::new(5)));
    m5.borrow_mut().left = Some(m3);
    m5.borrow_mut().right = Some(m6);

    assert_eq!(Solution::kth_smallest(Some(m5), 3), 3);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 中序遍历BST得到有序序列，返回第k个元素。
//
// 图示：
//
//     root = [3,1,4,null,2], k = 1
//
//             3
//            / \
//           1   4
//            \
//             2
//
//     ┌─────────────────────────────────────────┐
//     │  中序遍历序列: 1, 2, 3, 4              │
//     │  第 1 小的元素 = 1                     │
//     │  第 2 小的元素 = 2                     │
//     │  ...                                    │
//     │  用显式栈实现迭代式中序遍历,          │
//     │  每弹出一个节点就把 k-1,              │
//     │  k 减到 0 时即为答案                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(H + k)，H 为树高（最坏为 O(n)）
// 空间复杂度：O(H)，栈中最多存树高的节点
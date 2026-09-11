// LeetCode 112. 路径总和 (Path Sum)
//
// 题目描述：
// 给你二叉树的根节点 root 和一个表示目标和的整数 targetSum。
// 判断该树中是否存在根节点到叶子节点的路径，这条路径上所有节点值相加等于目标和 targetSum。
//
// 示例：
// 输入：root = [5,4,8,11,null,13,4,7,2,null,null,null,1], targetSum = 22
// 输出：true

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
    pub fn has_path_sum(root: Option<Rc<RefCell<TreeNode>>>, target_sum: i32) -> bool {
        let node = match root {
            None => return false,
            Some(rc) => rc,
        };
        {
            let b = node.borrow();
            if b.left.is_none() && b.right.is_none() {
                return b.val == target_sum;
            }
        }
        let val = node.borrow().val;
        let left = node.borrow().left.clone();
        let right = node.borrow().right.clone();
        Self::has_path_sum(left, target_sum - val)
            || Self::has_path_sum(right, target_sum - val)
    }
}

fn main() {
    // 建树: [5,4,8,11,null,13,4,7,2,null,null,null,1]
    let node7 = Rc::new(RefCell::new(TreeNode::new(7)));
    let node2 = Rc::new(RefCell::new(TreeNode::new(2)));
    let mut n11 = TreeNode::new(11);
    n11.left = Some(node7);
    n11.right = Some(node2);

    let node13 = Rc::new(RefCell::new(TreeNode::new(13)));
    let node1 = Rc::new(RefCell::new(TreeNode::new(1)));
    let mut n4r = TreeNode::new(4);
    n4r.right = Some(node1);
    let mut n8 = TreeNode::new(8);
    n8.left = Some(node13);
    n8.right = Some(Rc::new(RefCell::new(n4r)));

    let mut n4 = TreeNode::new(4);
    n4.left = Some(Rc::new(RefCell::new(n11)));
    let mut n5 = TreeNode::new(5);
    n5.left = Some(Rc::new(RefCell::new(n4)));
    n5.right = Some(Rc::new(RefCell::new(n8)));

    assert!(Solution::has_path_sum(Some(Rc::new(RefCell::new(n5))), 22));
    println!("✓ 测试1通过");

    // 测试2: root = [1,2,3], targetSum = 5 -> false
    let node2b = Rc::new(RefCell::new(TreeNode::new(2)));
    let node3b = Rc::new(RefCell::new(TreeNode::new(3)));
    let mut n1b = TreeNode::new(1);
    n1b.left = Some(node2b);
    n1b.right = Some(node3b);
    assert!(!Solution::has_path_sum(Some(Rc::new(RefCell::new(n1b))), 5));
    println!("✓ 测试2通过");

    // 测试3: 空树 -> false
    assert!(!Solution::has_path_sum(None, 0));
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 递归，每次减去当前节点值，到达叶子时判断剩余值是否为0。
//
// 图示：
//
//          5
//         / \
//        4   8
//       /   / \
//      11  13  4
//     /  \      \
//    7    2      1
//
//     ┌─────────────────────────────────────────┐
//     │  路径: 5→4→11→2                        │
//     │  5+4+11+2 = 22 ✓                       │
//     │                                          │
//     │  递归过程：                             │
//     │  22-5=17, 17-4=13, 13-11=2, 2-2=0     │
//     │  到达叶子，剩余0，返回True             │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)
// LeetCode 102. 二叉树的层序遍历 (Binary Tree Level Order Traversal)
//
// 题目描述：
// 给你二叉树的根节点 root，返回其节点值的层序遍历。即从左到右，逐层遍历。
//
// 示例：
// 输入：root = [3,9,20,null,null,15,7]
// 输出：[[3],[9,20],[15,7]]

use std::cell::RefCell;
use std::collections::VecDeque;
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
    pub fn level_order(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<Vec<i32>> {
        let mut result: Vec<Vec<i32>> = Vec::new();
        if root.is_none() {
            return result;
        }

        let mut queue: VecDeque<Rc<RefCell<TreeNode>>> = VecDeque::new();
        queue.push_back(root.unwrap());

        while !queue.is_empty() {
            let level_size = queue.len();
            let mut level: Vec<i32> = Vec::new();
            for _ in 0..level_size {
                let node = queue.pop_front().unwrap();
                let node = node.borrow();
                level.push(node.val);
                if let Some(left) = &node.left {
                    queue.push_back(left.clone());
                }
                if let Some(right) = &node.right {
                    queue.push_back(right.clone());
                }
            }
            result.push(level);
        }

        result
    }
}

fn node(val: i32) -> Rc<RefCell<TreeNode>> {
    Rc::new(RefCell::new(TreeNode::new(val)))
}

fn main() {
    // root = [3,9,20,null,null,15,7]
    let n7 = node(7);
    let n15 = node(15);
    let mut n20 = TreeNode::new(20);
    n20.left = Some(n15);
    n20.right = Some(n7);
    let n9 = node(9);
    let mut n3 = TreeNode::new(3);
    n3.left = Some(n9);
    n3.right = Some(Rc::new(RefCell::new(n20)));
    let root = Some(Rc::new(RefCell::new(n3)));

    assert_eq!(Solution::level_order(root), vec![vec![3], vec![9, 20], vec![15, 7]]);
    assert_eq!(Solution::level_order(None), Vec::<Vec<i32>>::new());
    println!("✓ 测试通过: [[3],[9,20],[15,7]] 且空树返回空");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// BFS，用队列逐层遍历。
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
//     │  队列初始: [3]                          │
//     │  层1: 弹出3 → 收集[3], 入队9,20        │
//     │  队列: [9, 20]                          │
//     │  层2: 弹出9,20 → 收集[9,20], 入队15,7  │
//     │  队列: [15, 7]                          │
//     │  层3: 弹出15,7 → 收集[15,7]            │
//     │                                          │
//     │  结果: [[3],[9,20],[15,7]]             │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
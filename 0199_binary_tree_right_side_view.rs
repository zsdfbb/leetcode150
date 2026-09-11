// LeetCode 199. 二叉树的右视图 (Binary Tree Right Side View)
//
// 题目描述：
// 给定一个二叉树的根节点 root，想象自己站在它的右侧，按照从顶部到底部的顺序，返回从右侧所能看到的节点值。
//
// 示例：
// 输入：root = [1,2,3,null,5,null,4]
// 输出：[1,3,4]

use std::rc::Rc;
use std::cell::RefCell;
use std::collections::VecDeque;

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
    pub fn right_side_view(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<i32> {
        let mut result = Vec::new();
        let mut queue = VecDeque::new();
        if let Some(r) = root {
            queue.push_back(r);
        }

        while !queue.is_empty() {
            let level_size = queue.len();
            for i in 0..level_size {
                let node = queue.pop_front().unwrap();
                let node = node.borrow();
                if i == level_size - 1 {
                    result.push(node.val);
                }
                if let Some(l) = &node.left {
                    queue.push_back(l.clone());
                }
                if let Some(r) = &node.right {
                    queue.push_back(r.clone());
                }
            }
        }

        result
    }
}

fn main() {
    // 建树: 1(2(-,5), 3(-,4))，与 .py 测试一致
    let node5 = Rc::new(RefCell::new(TreeNode::new(5)));
    let mut n2 = TreeNode::new(2);
    n2.right = Some(node5);

    let node4 = Rc::new(RefCell::new(TreeNode::new(4)));
    let mut n3 = TreeNode::new(3);
    n3.right = Some(node4);

    let mut n1 = TreeNode::new(1);
    n1.left = Some(Rc::new(RefCell::new(n2)));
    n1.right = Some(Rc::new(RefCell::new(n3)));

    assert_eq!(Solution::right_side_view(Some(Rc::new(RefCell::new(n1)))), vec![1, 3, 4]);
    println!("✓ 测试通过: [1,3,4]");

    assert_eq!(Solution::right_side_view(None), Vec::<i32>::new());
    println!("✓ 测试2通过: 空树");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// BFS层序遍历，每层最后一个节点加入结果。
//
// 图示：
//
//          1          ← 从右边看
//         / \              |
//        2   3        ← 看到 1, 3, 4
//         \   \
//          5   4
//
//     ┌─────────────────────────────────────────┐
//     │  层1: [1] → 最后一个: 1               │
//     │  层2: [2, 3] → 最后一个: 3            │
//     │  层3: [5, 4] → 最后一个: 4            │
//     │                                          │
//     │  结果: [1, 3, 4]                        │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
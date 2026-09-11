// LeetCode 637. 二叉树的层平均值 (Average of Levels in Binary Tree)
//
// 题目描述：
// 给定一个非空二叉树的根节点 root ,以数组的形式返回每一层节点的平均值。
// 与实际答案相差 10^-5 以内的答案可以被接受。
//
// 示例：
// 输入：root = [3,9,20,null,null,15,7]
// 输出：[3.00000,14.50000,11.00000]
// 解释：第 0 层的平均值是 3,第 1 层是 (9 + 20) / 2 = 14.5,第 2 层是 (15 + 7) / 2 = 11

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
    pub fn average_of_levels(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<f64> {
        if root.is_none() {
            return Vec::new();
        }

        let mut result = Vec::new();
        let mut queue: VecDeque<Rc<RefCell<TreeNode>>> = VecDeque::new();
        queue.push_back(root.unwrap());

        while !queue.is_empty() {
            let level_count = queue.len();
            let mut level_sum: i64 = 0;
            for _ in 0..level_count {
                let node = queue.pop_front().unwrap();
                let n = node.borrow();
                level_sum += n.val as i64;
                if let Some(left) = &n.left {
                    queue.push_back(left.clone());
                }
                if let Some(right) = &n.right {
                    queue.push_back(right.clone());
                }
            }
            result.push(level_sum as f64 / level_count as f64);
        }

        result
    }
}

fn main() {
    // 测试1: root = [3,9,20,null,null,15,7] → [3.0, 14.5, 11.0]
    let node7 = Rc::new(RefCell::new(TreeNode::new(7)));
    let node15 = Rc::new(RefCell::new(TreeNode::new(15)));
    let mut n20 = TreeNode::new(20);
    n20.left = Some(node15);
    n20.right = Some(node7);
    let mut n3 = TreeNode::new(3);
    n3.left = Some(Rc::new(RefCell::new(TreeNode::new(9))));
    n3.right = Some(Rc::new(RefCell::new(n20)));
    let root = Some(Rc::new(RefCell::new(n3)));
    let res = Solution::average_of_levels(root);
    assert!((res[0] - 3.0).abs() < 1e-5);
    assert!((res[1] - 14.5).abs() < 1e-5);
    assert!((res[2] - 11.0).abs() < 1e-5);
    println!("✓ 测试1通过");

    // 测试2: 空树 → []
    assert!(Solution::average_of_levels(None).is_empty());
    println!("✓ 测试2通过");

    // 测试3: [2147483647,2147483647,2147483647]
    let mut t0 = TreeNode::new(2147483647);
    t0.left = Some(Rc::new(RefCell::new(TreeNode::new(2147483647))));
    t0.right = Some(Rc::new(RefCell::new(TreeNode::new(2147483647))));
    let res2 = Solution::average_of_levels(Some(Rc::new(RefCell::new(t0))));
    assert!((res2[0] - 2147483647.0).abs() < 1e-5);
    assert!((res2[1] - 2147483647.0).abs() < 1e-5);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// BFS 层序遍历。在处理每一层时,用 level_sum 累加该层所有节点的值,
// 再除以该层节点数 level_count（即当前队列长度）,即得该层平均值。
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
//     │  初始: queue = [3]                      │
//     │                                          │
//     │  第 0 层:                                │
//     │    level_sum = 3, count = 1            │
//     │    avg = 3 / 1 = 3.0                   │
//     │    入队: 9, 20                          │
//     │                                          │
//     │  第 1 层:                                │
//     │    level_sum = 9 + 20 = 29, count = 2  │
//     │    avg = 29 / 2 = 14.5                 │
//     │    入队: 15, 7                          │
//     │                                          │
//     │  第 2 层:                                │
//     │    level_sum = 15 + 7 = 22, count = 2  │
//     │    avg = 22 / 2 = 11.0                 │
//     └─────────────────────────────────────────┘
//
//     结果: [3.0, 14.5, 11.0]
//
// 时间复杂度：O(n)
// 空间复杂度：O(m),m 是某一层最大节点数(队列最大长度)
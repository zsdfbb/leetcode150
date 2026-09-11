// LeetCode 103. 二叉树的锯齿形层序遍历 (Binary Tree Zigzag Level Order Traversal)
//
// 题目描述：
// 给定一个二叉树，返回其节点值的锯齿形层序遍历。（即先从左往右，再从右往左进行下一层遍历，
// 以此类推，层与层之间交替进行）。
//
// 示例：
// 输入：root = [3,9,20,null,null,15,7]
// 输出：[[3],[20,9],[15,7]]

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
    pub fn zigzag_level_order(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<Vec<i32>> {
        let mut result: Vec<Vec<i32>> = Vec::new();
        if root.is_none() {
            return result;
        }

        let mut queue: VecDeque<Rc<RefCell<TreeNode>>> = VecDeque::new();
        queue.push_back(root.unwrap());
        let mut left_to_right = true;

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
            if !left_to_right {
                level.reverse();
            }
            result.push(level);
            left_to_right = !left_to_right;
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

    assert_eq!(
        Solution::zigzag_level_order(root),
        vec![vec![3], vec![20, 9], vec![15, 7]]
    );
    println!("✓ 测试1通过: [3,9,20,null,null,15,7] -> [[3],[20,9],[15,7]]");

    assert_eq!(Solution::zigzag_level_order(None), Vec::<Vec<i32>>::new());
    println!("✓ 测试2通过: 空树 -> []");

    // root2 = [1,2,3,4,null,null,5]
    let s5 = node(5);
    let mut s3 = TreeNode::new(3);
    s3.right = Some(s5);
    let s4 = node(4);
    let mut s2 = TreeNode::new(2);
    s2.left = Some(s4);
    let mut s1 = TreeNode::new(1);
    s1.left = Some(Rc::new(RefCell::new(s2)));
    s1.right = Some(Rc::new(RefCell::new(s3)));

    assert_eq!(
        Solution::zigzag_level_order(Some(Rc::new(RefCell::new(s1)))),
        vec![vec![1], vec![3, 2], vec![4, 5]]
    );
    println!("✓ 测试3通过: [1,2,3,4,null,null,5] -> [[1],[3,2],[4,5]]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// BFS 层序遍历，收集每一层的节点值。偶数层（0,2,4...）从左到右，
// 奇数层（1,3,5...）从右到左。使用 left_to_right 标志位切换方向。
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
//     │  第 0 层（左→右）：[3]                  │
//     │  第 1 层（右→左）：[20, 9]              │
//     │  第 2 层（左→右）：[15, 7]              │
//     └─────────────────────────────────────────┘
//
//     反转处理：
//     ┌─────────────────────────────────────────┐
//     │  3 的左子=9，右子=20                   │
//     │  BFS 按左→右遍历，第 1 层收集 = [9,20] │
//     │  锯齿形要求第 1 层（右→左）输出 [20,9] │
//     │  → 需要反转                            │
//     │                                          │
//     │  第 2 层：20 的左子=15，右子=7         │
//     │  BFS 收集 = [15,7]                     │
//     │  锯齿形第 2 层（左→右）输出 [15,7]     │
//     │  → 无需反转                            │
//     │                                          │
//     │  结论：偶数层保持，奇数层反转           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
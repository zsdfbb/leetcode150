// LeetCode 105. 从前序与中序遍历序列构造二叉树 (Construct Binary Tree from Preorder and Inorder Traversal)
//
// 题目描述：
// 给定两个整数数组 preorder 和 inorder，其中 preorder 是二叉树的前序遍历，inorder 是同一棵树的中序遍历。
// 请构造二叉树并返回其根节点。
//
// 示例：
// 输入：preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
// 输出：[3,9,20,null,null,15,7]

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
    pub fn build_tree(preorder: Vec<i32>, inorder: Vec<i32>) -> Option<Rc<RefCell<TreeNode>>> {
        fn helper(pre: &[i32], ino: &[i32]) -> Option<Rc<RefCell<TreeNode>>> {
            if pre.is_empty() || ino.is_empty() {
                return None;
            }
            let root_val = pre[0];
            let mid = ino.iter().position(|&x| x == root_val)?;
            let node = Rc::new(RefCell::new(TreeNode::new(root_val)));
            node.borrow_mut().left = helper(&pre[1..=mid], &ino[..mid]);
            node.borrow_mut().right = helper(&pre[mid + 1..], &ino[mid + 1..]);
            Some(node)
        }
        helper(&preorder, &inorder)
    }
}

// 前序遍历辅助(验证用)
fn preorder_traverse(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<i32> {
    match root {
        None => vec![],
        Some(node) => {
            let mut v = vec![node.borrow().val];
            v.extend(preorder_traverse(node.borrow().left.clone()));
            v.extend(preorder_traverse(node.borrow().right.clone()));
            v
        }
    }
}

// 按层序遍历: None 表示空位, 去掉末尾连续 None(与 Python tree_to_list 一致)
fn level_order(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<Option<i32>> {
    let mut out = Vec::new();
    let mut queue: VecDeque<Option<Rc<RefCell<TreeNode>>>> = VecDeque::new();
    queue.push_back(root);
    while let Some(node) = queue.pop_front() {
        if let Some(rc) = node {
            out.push(Some(rc.borrow().val));
            queue.push_back(rc.borrow().left.clone());
            queue.push_back(rc.borrow().right.clone());
        } else {
            out.push(None);
        }
    }
    while out.len() > 0 && out[out.len() - 1].is_none() {
        out.pop();
    }
    out
}

fn print_level_order(root: Option<Rc<RefCell<TreeNode>>>) {
    let vals = level_order(root);
    let parts: Vec<String> = vals
        .iter()
        .map(|v| match v {
            Some(n) => n.to_string(),
            None => "null".to_string(),
        })
        .collect();
    println!("按层序遍历: [{}]", parts.join(","));
}

fn main() {
    let root = Solution::build_tree(vec![3, 9, 20, 15, 7], vec![9, 3, 15, 20, 7]);

    // 前序遍历验证
    assert_eq!(preorder_traverse(root.clone()), vec![3, 9, 20, 15, 7]);

    // 按层序遍历验证: 期望 [3,9,20,null,null,15,7]
    let lo = level_order(root.clone());
    let expect: Vec<Option<i32>> = vec![
        Some(3), Some(9), Some(20), None, None, Some(15), Some(7),
    ];
    assert_eq!(lo, expect);
    print_level_order(root.clone());

    println!("✓ 测试1通过");
    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 前序遍历第一个元素是根节点，在中序遍历中找到根的位置，左边是左子树，右边是右子树。
//
// 图示：
//
//     preorder = [3, 9, 20, 15, 7]
//     inorder =  [9, 3, 15, 20, 7]
//
//     ┌─────────────────────────────────────────┐
//     │  根 = 3 (preorder[0])                  │
//     │  中序中 3 的位置 = 1                    │
//     │                                          │
//     │  左子树:                                │
//     │    preorder = [9]                       │
//     │    inorder = [9]                        │
//     │    → 节点 9                             │
//     │                                          │
//     │  右子树:                                │
//     │    preorder = [20, 15, 7]              │
//     │    inorder = [15, 20, 7]               │
//     │    → 根 20，左 15，右 7                │
//     │                                          │
//     │  构造结果:                              │
//     │       3                                 │
//     │      / \                                │
//     │     9  20                               │
//     │        / \                              │
//     │       15  7                             │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
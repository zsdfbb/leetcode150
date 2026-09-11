// LeetCode 108. 将有序数组转换为二叉搜索树 (Convert Sorted Array to Binary Search Tree)
//
// 题目描述：
// 给你一个整数数组 nums，其中元素已经按升序排列，请你将其转换为一棵高度平衡二叉搜索树。
//
// 示例：
// 输入：nums = [-10,-3,0,5,9]
// 输出：[0,-3,9,-10,null,5]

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
    pub fn sorted_array_to_bst(nums: Vec<i32>) -> Option<Rc<RefCell<TreeNode>>> {
        fn helper(nums: &[i32]) -> Option<Rc<RefCell<TreeNode>>> {
            if nums.is_empty() {
                return None;
            }
            let mid = (nums.len() - 1) / 2;
            let node = Rc::new(RefCell::new(TreeNode::new(nums[mid])));
            node.borrow_mut().left = helper(&nums[..mid]);
            node.borrow_mut().right = helper(&nums[mid + 1..]);
            Some(node)
        }
        helper(&nums)
    }
}

// 按层序遍历: None 表示空位, 去掉末尾连续 None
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
    let root = Solution::sorted_array_to_bst(vec![-10, -3, 0, 5, 9]);
    assert!(root.is_some());
    assert_eq!(root.clone().unwrap().borrow().val, 0); // 中间元素作为根

    // 按层序遍历验证: [0,-10,5,null,-3,null,9]
    let lo = level_order(root.clone());
    let expect: Vec<Option<i32>> = vec![
        Some(0), Some(-10), Some(5), None, Some(-3), None, Some(9),
    ];
    assert_eq!(lo, expect);
    print_level_order(root.clone());

    println!("✓ 测试通过!");
    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 取中间元素作为根节点，递归构建左右子树。
// LeetCode 106. 从中序与后序遍历序列构造二叉树 (Construct Binary Tree from Inorder and Postorder Traversal)
//
// 题目描述：
// 给定两个整数数组 inorder 和 postorder ，其中 inorder 是二叉树的中序遍历，
// postorder 是同一棵树的后序遍历，请你构造并返回这颗二叉树。
//
// 示例：
// 输入：inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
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
    pub fn build_tree(inorder: Vec<i32>, postorder: Vec<i32>) -> Option<Rc<RefCell<TreeNode>>> {
        fn helper(ino: &[i32], post: &[i32]) -> Option<Rc<RefCell<TreeNode>>> {
            if ino.is_empty() || post.is_empty() {
                return None;
            }
            // 后序遍历的最后一个元素是根节点
            let root_val = post[post.len() - 1];
            let mid = ino.iter().position(|&x| x == root_val)?;
            let node = Rc::new(RefCell::new(TreeNode::new(root_val)));
            // 左子树: inorder[0..mid], postorder[0..mid]
            node.borrow_mut().left = helper(&ino[..mid], &post[..mid]);
            // 右子树: inorder[mid+1..], postorder[mid..post.len()-1]
            node.borrow_mut().right = helper(&ino[mid + 1..], &post[mid..post.len() - 1]);
            Some(node)
        }
        helper(&inorder, &postorder)
    }
}

// 中序遍历辅助(验证用)
fn inorder_traverse(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<i32> {
    match root {
        None => vec![],
        Some(node) => {
            let mut v = inorder_traverse(node.borrow().left.clone());
            v.push(node.borrow().val);
            v.extend(inorder_traverse(node.borrow().right.clone()));
            v
        }
    }
}

// 后序遍历辅助(验证用)
fn postorder_traverse(root: Option<Rc<RefCell<TreeNode>>>) -> Vec<i32> {
    match root {
        None => vec![],
        Some(node) => {
            let mut v = postorder_traverse(node.borrow().left.clone());
            v.extend(postorder_traverse(node.borrow().right.clone()));
            v.push(node.borrow().val);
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
    // 测试1: inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
    let root = Solution::build_tree(vec![9, 3, 15, 20, 7], vec![9, 15, 7, 20, 3]);
    assert_eq!(inorder_traverse(root.clone()), vec![9, 3, 15, 20, 7]);
    assert_eq!(postorder_traverse(root.clone()), vec![9, 15, 7, 20, 3]);

    // 按层序遍历验证: 期望 [3,9,20,null,null,15,7]
    let lo = level_order(root.clone());
    let expect: Vec<Option<i32>> = vec![
        Some(3), Some(9), Some(20), None, None, Some(15), Some(7),
    ];
    assert_eq!(lo, expect);
    print_level_order(root.clone());
    println!("✓ 测试1通过");

    // 测试2: 空树
    assert!(Solution::build_tree(vec![], vec![]).is_none());
    println!("✓ 测试2通过");

    // 测试3: 单节点
    let root2 = Solution::build_tree(vec![1], vec![1]).unwrap();
    assert_eq!(root2.borrow().val, 1);
    assert!(root2.borrow().left.is_none());
    assert!(root2.borrow().right.is_none());
    println!("✓ 测试3通过");

    // 测试4: 左斜树 inorder = [2,1], postorder = [2,1]
    let root3 = Solution::build_tree(vec![2, 1], vec![2, 1]).unwrap();
    {
        let b = root3.borrow();
        assert_eq!(b.val, 1);
        assert!(b.right.is_none());
        let left = b.left.clone().unwrap();
        assert_eq!(left.borrow().val, 2);
    }
    println!("✓ 测试4通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 后序遍历的最后一个元素一定是根节点。在中序遍历中找到该根节点的位置 mid，
// 则 mid 左侧是左子树的中序序列，mid 右侧是右子树的中序序列。
// 对应的后序序列也可以按长度切分:左子树取前 mid 个,右子树取中间部分(去掉末尾根)。
//
// 图示：
//
//     inorder  = [9, 3, 15, 20, 7]
//     postorder = [9, 15, 7, 20, 3]
//
//               3       ← postorder[-1]
//              / \
//             9   20    ← inorder 中 3 的位置分割
//                /  \
//               15   7
//
//     切分过程:
//     ┌─────────────────────────────────────────┐
//     │  postorder 末位 = 3 → 根                │
//     │  inorder 中 3 的位置 mid = 1            │
//     │                                          │
//     │  左子树:                                  │
//     │    inorder  = [9]                       │
//     │    postorder = [9]                      │
//     │  右子树:                                  │
//     │    inorder  = [15, 20, 7]               │
//     │    postorder = [15, 7, 20]              │
//     │                                          │
//     │  右子树继续:                              │
//     │    postorder 末位 = 20 → 根             │
//     │    inorder 中 20 位置 mid = 1            │
//     │    左: inorder=[15], postorder=[15]    │
//     │    右: inorder=[7], postorder=[7]      │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n^2)（inorder.index 是 O(n)，递归 n 层）
// 空间复杂度：O(n^2)（切片创建新数组），可优化到 O(n) 用哈希表定位 mid
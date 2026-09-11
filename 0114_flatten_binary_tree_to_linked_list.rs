// LeetCode 114. 二叉树展开为链表 (Flatten Binary Tree to Linked List)
//
// 题目描述：
// 给你二叉树的根结点 root，请你将它展开为一个单链表：
// 展开后的单链表应该与二叉树的前序遍历顺序相同，使用 right 子节点指针指向下一个节点。
//
// 示例：
// 输入：root = [1,2,5,3,4,null,6]
// 输出：[1,null,2,null,3,null,4,null,5,null,6]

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
    pub fn flatten(root: &mut Option<Rc<RefCell<TreeNode>>>) {
        let mut curr = root.clone();
        while let Some(node) = curr {
            // 若存在左子树, 把左子树搬到 right 位置, 原右子树接到左子树最右节点
            let left = node.borrow().left.clone();
            if left.is_some() {
                let mut pred = left.unwrap();
                // 找左子树最右节点(前驱)
                loop {
                    let next = pred.borrow().right.clone();
                    match next {
                        Some(nxt) => pred = nxt,
                        None => break,
                    }
                }
                // 前驱.right = 当前节点.right
                let node_right = node.borrow().right.clone();
                pred.borrow_mut().right = node_right;
                // 当前节点.right = 左子树; 当前节点.left = None
                let mut nb = node.borrow_mut();
                nb.right = nb.left.take();
            }
            let next = node.borrow().right.clone();
            curr = next;
        }
    }
}

fn main() {
    // 建树: root = [1,2,5,3,4,null,6]
    let node3 = Rc::new(RefCell::new(TreeNode::new(3)));
    let node4 = Rc::new(RefCell::new(TreeNode::new(4)));
    let mut n2 = TreeNode::new(2);
    n2.left = Some(node3);
    n2.right = Some(node4);

    let node6 = Rc::new(RefCell::new(TreeNode::new(6)));
    let mut n5 = TreeNode::new(5);
    n5.right = Some(node6);
    let mut n1 = TreeNode::new(1);
    n1.left = Some(Rc::new(RefCell::new(n2)));
    n1.right = Some(Rc::new(RefCell::new(n5)));

    let root = Rc::new(RefCell::new(n1));
    Solution::flatten(&mut Some(root.clone()));

    // 展开后按 right 链遍历, 期望 [1,2,3,4,5,6] 且所有 left 为 None
    let mut cur = Some(root);
    let expected = [1, 2, 3, 4, 5, 6];
    for &v in &expected {
        let rc = cur.clone().unwrap();
        {
            let b = rc.borrow();
            assert_eq!(b.val, v);
            assert!(b.left.is_none());
        }
        cur = rc.borrow().right.clone();
    }
    assert!(cur.is_none());
    println!("✓ 测试通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 将左子树插入到右子树位置，将原右子树接到左子树的最右节点。
//
// 图示：
//
//     原始:         展开后:
//        1              1
//       / \              \
//      2   5      →       2
//     / \   \              \
//    3   4   6              3
//                            \
//                             4
//                              \
//                               5
//                                \
//                                 6
//
//     ┌─────────────────────────────────────────┐
//     │  步骤1: 找到 2 的最右节点 4            │
//     │  4.right = 5 (原右子树)                │
//     │                                          │
//     │  步骤2: 1.right = 2, 1.left = None    │
//     │                                          │
//     │  步骤3: 2 的左子树处理完毕            │
//     │  继续处理 3, 4, 5, 6                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
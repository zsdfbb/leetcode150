// LeetCode 173. 二叉搜索树迭代器 (Binary Search Tree Iterator)
//
// 题目描述：
// 实现一个二叉搜索树迭代器类 BSTIterator，表示一个按中序遍历二叉搜索树的迭代器。
// BSTIterator(TreeNode root) 初始化 BSTIterator 类的一个对象，BST 的根节点 root 作为类的成员变量给出。
// int next() 返回BST中下一个最小的数。
// boolean hasNext() 如果向树中遍历还有元素，则返回 true。
//
// 示例：
// 输入：root = [7,3,15,null,9,20]
// 输出：[3,7,9,15,20]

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

/* 迭代器用栈保存"待访问"路径上的节点，模拟中序遍历 */
struct BSTIterator {
    stack: Vec<Rc<RefCell<TreeNode>>>,
}

impl BSTIterator {
    fn new(root: Option<Rc<RefCell<TreeNode>>>) -> Self {
        let mut it = BSTIterator { stack: Vec::new() };
        it.push_leftmost(root);
        it
    }

    fn push_leftmost(&mut self, mut node: Option<Rc<RefCell<TreeNode>>>) {
        while let Some(n) = node {
            self.stack.push(n.clone());
            node = n.borrow().left.clone();
        }
    }

    fn next(&mut self) -> i32 {
        let top = self.stack.pop().unwrap();
        let right = top.borrow().right.clone();
        let val = top.borrow().val;
        if right.is_some() {
            self.push_leftmost(right);
        }
        val
    }

    fn has_next(&self) -> bool {
        !self.stack.is_empty()
    }
}

fn main() {
    // 建树: 7(3(-,9), 15(-,20))，与 .py 测试一致
    let node9 = Rc::new(RefCell::new(TreeNode::new(9)));
    let mut n3 = TreeNode::new(3);
    n3.right = Some(node9);

    let node20 = Rc::new(RefCell::new(TreeNode::new(20)));
    let mut n15 = TreeNode::new(15);
    n15.right = Some(node20);

    let mut n7 = TreeNode::new(7);
    n7.left = Some(Rc::new(RefCell::new(n3)));
    n7.right = Some(Rc::new(RefCell::new(n15)));

    let mut it = BSTIterator::new(Some(Rc::new(RefCell::new(n7))));
    let mut result = Vec::new();
    while it.has_next() {
        result.push(it.next());
    }
    assert_eq!(result, vec![3, 9, 7, 15, 20]);
    println!("✓ 测试通过: 中序遍历 = [3,9,7,15,20]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 使用栈模拟中序遍历。初始化时把根节点到最左叶子路径上的所有节点入栈；
// 每次 next() 弹出栈顶（即当前最小值），若它有右子树，则把右子树的最左路径压栈。
//
// 图示：
//
//          7
//         / \
//        3   15
//         \    \
//          9    20
//
//     ┌─────────────────────────────────────────┐
//     │  初始化: 压入 7 → 3                      │
//     │  stack = [7, 3]                           │
//     │                                           │
//     │  next(): 弹出 3 → 3，其右子树 9 入栈     │
//     │  stack = [7, 9]                           │
//     │  next(): 弹出 9 → 9                       │
//     │  stack = [7]                              │
//     │  next(): 弹出 7 → 7，其右子树 15 入栈    │
//     │  stack = [15]                             │
//     │  next(): 弹出 15 → 15，右子树 20 入栈    │
//     │  next(): 弹出 20 → 20                     │
//     │                                           │
//     │  遍历顺序: 3 → 9 → 7 → 15 → 20           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：hasNext O(1)，共 n 次 next() 均摊 O(1)
// 空间复杂度：O(h)，h 是树高（栈的最大深度）
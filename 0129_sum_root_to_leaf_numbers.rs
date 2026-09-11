// LeetCode 129. 求根节点到叶节点数字之和 (Sum Root to Leaf Numbers)
//
// 题目描述：
// 给你一个二叉树的根节点 root，树中每个节点都存放有一个 0 到 9 之间的数字。
// 每条从根节点到叶节点的路径都代表一个数字，计算所有路径表示的数字之和。
//
// 示例：
// 输入：root = [1,2,3]
// 输出：25
// 解释：从根到叶子的路径 1->2 代表数字 12，1->3 代表数字 13。
//      12 + 13 = 25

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
    pub fn sum_numbers(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        fn dfs(node: Option<Rc<RefCell<TreeNode>>>, current: i32) -> i32 {
            let node = match node {
                None => return 0,
                Some(n) => n,
            };
            let node = node.borrow();
            let current = current * 10 + node.val;

            if node.left.is_none() && node.right.is_none() {
                return current;
            }

            dfs(node.left.clone(), current) + dfs(node.right.clone(), current)
        }

        dfs(root, 0)
    }
}

fn main() {
    // 用例1: root = [1,2,3]
    let n2 = Rc::new(RefCell::new(TreeNode::new(2)));
    let n3 = Rc::new(RefCell::new(TreeNode::new(3)));
    let mut r1 = TreeNode::new(1);
    r1.left = Some(n2);
    r1.right = Some(n3);
    assert_eq!(Solution::sum_numbers(Some(Rc::new(RefCell::new(r1)))), 25);
    println!("✓ 测试1通过: 12+13=25");

    // 用例2: root = [4,9,0,5,1]
    let n5 = Rc::new(RefCell::new(TreeNode::new(5)));
    let n1 = Rc::new(RefCell::new(TreeNode::new(1)));
    let mut n9 = TreeNode::new(9);
    n9.left = Some(n5);
    n9.right = Some(n1);
    let n0 = Rc::new(RefCell::new(TreeNode::new(0)));
    let mut r4 = TreeNode::new(4);
    r4.left = Some(Rc::new(RefCell::new(n9)));
    r4.right = Some(n0);
    assert_eq!(Solution::sum_numbers(Some(Rc::new(RefCell::new(r4)))), 1026);
    println!("✓ 测试2通过: 495+491+40=1026");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 深度优先搜索，每到一个节点更新当前路径表示的数字。
//
// 图示：
//
//     root =    4
//             /   \
//            9     0
//           / \
//          5   1
//
//     ┌─────────────────────────────────────────┐
//     │  路径 4→9→5: 数字 495                   │
//     │  路径 4→9→1: 数字 491                   │
//     │  路径 4→0:   数字 40                    │
//     │                                          │
//     │  总和 = 495 + 491 + 40 = 1026           │
//     └─────────────────────────────────────────┘
//
//     DFS 过程：
//     ┌─────────────────────────────────────────┐
//     │  dfs(4, 0):                             │
//     │    current = 0*10+4 = 4                 │
//     │                                          │
//     │    dfs(9, 4):                           │
//     │      current = 4*10+9 = 49              │
//     │                                          │
//     │      dfs(5, 49):                        │
//     │        current = 49*10+5 = 495          │
//     │        叶子，返回 495                   │
//     │                                          │
//     │      dfs(1, 49):                        │
//     │        current = 49*10+1 = 491          │
//     │        叶子，返回 491                   │
//     │                                          │
//     │    dfs(0, 4):                           │
//     │      current = 4*10+0 = 40              │
//     │      叶子，返回 40                      │
//     │                                          │
//     │  总和 = 495 + 491 + 40 = 1026          │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)
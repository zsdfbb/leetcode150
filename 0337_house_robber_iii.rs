// LeetCode 337. 打家劫舍 III (House Robber III)
//
// 题目描述：
// 小偷又发现了一个新的可行窃的地区。这个地区只有一处入口，树形结构。
// 如果两个直接相连的房子在同一天晚上被打劫，房屋将自动报警。
// 给定二叉树的根节点 root，返回在不触动警报的情况下，小偷一晚能够盗取的最高金额。
//
// 示例：
// 输入：root = [3,2,3,null,3,null,1]
// 输出：7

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
    pub fn rob(root: Option<Rc<RefCell<TreeNode>>>) -> i32 {
        let (rob, skip) = Self::dfs(&root);
        rob.max(skip)
    }

    // 返回 (偷本节点, 不偷本节点) 两种状态的最大收益
    fn dfs(node: &Option<Rc<RefCell<TreeNode>>>) -> (i32, i32) {
        match node {
            None => (0, 0),
            Some(n) => {
                let n = n.borrow();
                let (lrob, lskip) = Self::dfs(&n.left);
                let (rrob, rskip) = Self::dfs(&n.right);
                let rob = n.val + lskip + rskip;                        // 偷本节点，子节点只能不偷
                let skip = lrob.max(lskip) + rrob.max(rskip);           // 不偷本节点，子节点取各自最优
                (rob, skip)
            }
        }
    }
}

fn main() {
    // 测试1: root = [3,2,3,null,3,null,1] -> 7
    let mut n20 = TreeNode::new(3);   // 左子树 2 的右孩子 3
    let mut left2 = TreeNode::new(2);
    left2.right = Some(Rc::new(RefCell::new(n20)));
    let mut n30 = TreeNode::new(1);   // 右子树 3 的右孩子 1
    let mut right3 = TreeNode::new(3);
    right3.right = Some(Rc::new(RefCell::new(n30)));
    let mut root1 = TreeNode::new(3);
    root1.left = Some(Rc::new(RefCell::new(left2)));
    root1.right = Some(Rc::new(RefCell::new(right3)));

    assert_eq!(Solution::rob(Some(Rc::new(RefCell::new(root1)))), 7);
    println!("✓ 测试1通过");

    // 测试2: root = [3,4,5,1,3,null,1] -> 9
    let node_a = Rc::new(RefCell::new(TreeNode::new(1)));
    let node_b = Rc::new(RefCell::new(TreeNode::new(3)));
    let mut node4 = TreeNode::new(4);
    node4.left = Some(node_a);
    node4.right = Some(node_b);
    let node_c = Rc::new(RefCell::new(TreeNode::new(1)));
    let mut node5 = TreeNode::new(5);
    node5.right = Some(node_c);
    let mut root2 = TreeNode::new(3);
    root2.left = Some(Rc::new(RefCell::new(node4)));
    root2.right = Some(Rc::new(RefCell::new(node5)));

    assert_eq!(Solution::rob(Some(Rc::new(RefCell::new(root2)))), 9);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 后序遍历，每个节点返回 (偷, 不偷) 两种状态的最大值。
//
// 图示：
//
//          3
//         / \
//        4   5
//       / \   \
//      1   3   1
//
//     ┌─────────────────────────────────────────┐
//     │  叶子节点:                              │
//     │  节点1: (1, 0)                         │
//     │  节点3: (3, 0)                         │
//     │  节点1: (1, 0)                         │
//     │                                          │
//     │  节点4:                                │
//     │  rob = 4 + 0 + 0 = 4                  │
//     │  skip = max(1,0) + max(3,0) = 4       │
//     │  → (4, 4)                              │
//     │                                          │
//     │  节点5:                                │
//     │  rob = 5 + 0 + 0 = 5                  │
//     │  skip = 0 + max(1,0) = 1              │
//     │  → (5, 1)                              │
//     │                                          │
//     │  根节点3:                              │
//     │  rob = 3 + 4 + 1 = 8                  │
//     │  skip = max(4,4) + max(5,1) = 9       │
//     │  → (8, 9)                              │
//     │                                          │
//     │  结果: max(8, 9) = 9                   │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(h)
// LeetCode 138. 复制带随机指针的链表 (Copy List with Random Pointer)
//
// 题目描述：
// 给你一个长度为 n 的链表，每个节点包含一个额外的随机指针 random。
// 该指针可以指向链表中的任何节点或空节点。构造这个链表的深拷贝。
//
// 示例：
// 输入：head = [[7,null],[13,0],[11,4],[10,2],[1,0]]
// 输出：[[7,null],[13,0],[11,4],[10,2],[1,0]]

use std::rc::Rc;
use std::cell::RefCell;

#[derive(Debug)]
struct Node {
    val: i32,
    next: Option<Rc<RefCell<Node>>>,
    random: Option<Rc<RefCell<Node>>>,
}

impl Node {
    fn new(val: i32) -> Self {
        Node { val, next: None, random: None }
    }
}

struct Solution;

impl Solution {
    // 下标法：先按原链顺序创建新节点数组，再用 Rc::ptr_eq 求 random 在原链中的下标。
    pub fn copy_random_list(head: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let head = head?;

        // 收集原链所有节点（按下标）
        let mut orig: Vec<Rc<RefCell<Node>>> = Vec::new();
        let mut cur = Some(head.clone());
        while let Some(n) = cur {
            orig.push(n.clone());
            cur = n.borrow().next.clone();
        }
        let n = orig.len();

        // 求每个节点 random 在下标数组中的位置
        let mut rand_idx: Vec<Option<usize>> = vec![None; n];
        for i in 0..n {
            if let Some(r) = orig[i].borrow().random.clone() {
                for (j, node) in orig.iter().enumerate() {
                    if Rc::ptr_eq(node, &r) {
                        rand_idx[i] = Some(j);
                        break;
                    }
                }
            }
        }

        // 创建新节点数组（深拷贝，随机指针稍后设置）
        let mut clones: Vec<Rc<RefCell<Node>>> =
            (0..n).map(|_| Rc::new(RefCell::new(Node::new(0)))).collect();
        for i in 0..n {
            clones[i].borrow_mut().val = orig[i].borrow().val;
            clones[i].borrow_mut().next = if i + 1 < n { Some(clones[i + 1].clone()) } else { None };
            clones[i].borrow_mut().random = rand_idx[i].map(|j| clones[j].clone());
        }

        Some(clones[0].clone())
    }
}

/// 构造随机链表：arr[i] = (val, random_index)
fn create_list(arr: &[(i32, Option<usize>)]) -> Option<Rc<RefCell<Node>>> {
    let mut nodes: Vec<Rc<RefCell<Node>>> = Vec::new();
    for &(val, _) in arr {
        nodes.push(Rc::new(RefCell::new(Node::new(val))));
    }
    for i in 0..arr.len() {
        if i + 1 < arr.len() {
            nodes[i].borrow_mut().next = Some(nodes[i + 1].clone());
        }
        if let Some(ri) = arr[i].1 {
            nodes[i].borrow_mut().random = Some(nodes[ri].clone());
        }
    }
    nodes.first().cloned()
}

/// 序列化返回 (val, random_index)
fn to_list(head: &Option<Rc<RefCell<Node>>>) -> Vec<(i32, Option<usize>)> {
    let mut nodes: Vec<Rc<RefCell<Node>>> = Vec::new();
    let mut cur = head.clone();
    while let Some(n) = cur {
        nodes.push(n.clone());
        cur = n.borrow().next.clone();
    }
    let mut res = Vec::new();
    for node in &nodes {
        let mut ridx = None;
        if let Some(r) = node.borrow().random.clone() {
            for (j, other) in nodes.iter().enumerate() {
                if Rc::ptr_eq(other, &r) {
                    ridx = Some(j);
                    break;
                }
            }
        }
        res.push((node.borrow().val, ridx));
    }
    res
}

fn main() {
    let h1 = create_list(&[(7, None), (13, Some(0)), (11, Some(4)), (10, Some(2)), (1, Some(0))]);
    let c1 = Solution::copy_random_list(h1.clone());
    assert_eq!(to_list(&c1), vec![(7, None), (13, Some(0)), (11, Some(4)), (10, Some(2)), (1, Some(0))]);
    assert!(!Rc::ptr_eq(c1.as_ref().unwrap(), h1.as_ref().unwrap()));
    println!("✓ 测试1通过");

    let h2 = create_list(&[(1, Some(1)), (2, Some(1))]);
    let c2 = Solution::copy_random_list(h2);
    assert_eq!(to_list(&c2), vec![(1, Some(1)), (2, Some(1))]);
    println!("✓ 测试2通过");

    let h3 = create_list(&[(3, None), (3, Some(0)), (3, None)]);
    let c3 = Solution::copy_random_list(h3);
    assert_eq!(to_list(&c3), vec![(3, None), (3, Some(0)), (3, None)]);
    println!("✓ 测试3通过");

    assert!(Solution::copy_random_list(None).is_none());
    println!("✓ 测试4通过: 空链表");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 使用哈希表建立原节点到新节点的映射，然后连接新节点的 next 和 random。
// （Rust 实现用"原链下标"映射：先按顺序创建新节点数组，random 通过 Rc::ptr_eq
//   扫描原链求下标。）
//
// 图示：
//
//     原链表: 7 → 13 → 11 → 10 → 1
//             ↑    ↑    ↑    ↑    ↑
//            None  0    4    2    0
//
//     第1步：创建所有新节点
//     ┌─────────────────────────────────────────┐
//     │  原节点  →  新节点                      │
//     │  7      →  7'                           │
//     │  13     →  13'                          │
//     │  11     →  11'                          │
//     │  10     →  10'                          │
//     │  1      →  1'                           │
//     └─────────────────────────────────────────┘
//
//     第2步：连接 next 和 random
//     ┌─────────────────────────────────────────┐
//     │  7'  →  13' → 11' → 10' → 1'          │
//     │  ↑      ↑     ↑     ↑     ↑            │
//     │  None   7'    11'   10'   7'           │
//     │  (random)                                │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
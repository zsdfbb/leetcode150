// LeetCode 24. 两两交换链表中的节点 (Swap Nodes in Pairs)
//
// 题目描述：
// 给你一个链表，两两交换其中相邻的节点，并返回交换后的链表。
// 你不能只是单纯的改变节点内部的值，而是需要实际的进行节点交换。
//
// 示例：
// 输入：head = [1,2,3,4]
// 输出：[2,1,4,3]

#[derive(PartialEq, Eq, Clone, Debug)]
pub struct ListNode {
    pub val: i32,
    pub next: Option<Box<ListNode>>,
}

impl ListNode {
    fn new(val: i32) -> Self {
        ListNode { val, next: None }
    }
}

struct Solution;

impl Solution {
    pub fn swap_pairs(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        match head {
            None => None,
            Some(mut first) => match first.next.take() {
                None => Some(first),
                Some(mut second) => {
                    first.next = Self::swap_pairs(second.next.take());
                    second.next = Some(first);
                    Some(second)
                }
            },
        }
    }
}

fn create_list(arr: &[i32]) -> Option<Box<ListNode>> {
    let mut dummy = ListNode::new(0);
    let mut tail = &mut dummy;
    for &v in arr {
        tail.next = Some(Box::new(ListNode::new(v)));
        tail = tail.next.as_mut().unwrap();
    }
    dummy.next
}

fn to_vec(mut head: Option<Box<ListNode>>) -> Vec<i32> {
    let mut v = Vec::new();
    while let Some(node) = head {
        v.push(node.val);
        head = node.next;
    }
    v
}

fn main() {
    let h = create_list(&[1, 2, 3, 4]);
    assert_eq!(to_vec(Solution::swap_pairs(h)), vec![2, 1, 4, 3]);
    println!("✓ 测试1通过");

    let h = create_list(&[1, 2, 3]);
    assert_eq!(to_vec(Solution::swap_pairs(h)), vec![2, 1, 3]);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 用哑节点简化头节点处理，每次交换两个相邻节点。
//
// 图示：
//
//     1 → 2 → 3 → 4
//
//     ┌─────────────────────────────────────────┐
//     │  dummy → 1 → 2 → 3 → 4                │
//     │  prev   first second                   │
//     │                                          │
//     │  交换 1 和 2:                           │
//     │  dummy → 2 → 1 → 3 → 4                │
//     │  prev = 1                               │
//     │                                          │
//     │  交换 3 和 4:                           │
//     │  dummy → 2 → 1 → 4 → 3                │
//     │                                          │
//     │  结果: [2, 1, 4, 3]                    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)

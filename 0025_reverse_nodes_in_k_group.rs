// LeetCode 25. K 个一组翻转链表 (Reverse Nodes in k-Group)
//
// 题目描述：
// 给你链表的头节点 head，每 k 个节点一组进行翻转，请你返回修改后的链表。
// k 是正整数，且小于或等于链表的长度。如果节点总数不是 k 的整数倍，
// 那么请将最后剩余的节点保持原有顺序。
//
// 示例：
// 输入：head = [1,2,3,4,5], k = 2
// 输出：[2,1,4,3,5]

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
    pub fn reverse_k_group(head: Option<Box<ListNode>>, k: i32) -> Option<Box<ListNode>> {
        let k = k as usize;

        // 先数一数剩余节点是否够 k 个
        let mut count = 0;
        let mut cur = head.as_ref();
        while count < k {
            match cur {
                Some(n) => {
                    cur = n.next.as_ref();
                    count += 1;
                }
                None => return head, // 不足 k 个，保持原样
            }
        }

        // 翻转前 k 个节点
        let mut head = head;
        let mut prev: Option<Box<ListNode>> = None;
        let mut cur = head.take();
        for _ in 0..k {
            let mut node = cur.unwrap();
            cur = node.next.take();
            node.next = prev;
            prev = Some(node);
        }

        // 递归处理剩余部分，接到翻转段的尾部
        let rest = Self::reverse_k_group(cur, k as i32);
        let mut tail = prev.as_mut().unwrap();
        while tail.next.is_some() {
            tail = tail.next.as_mut().unwrap();
        }
        tail.next = rest;

        prev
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
    let h = create_list(&[1, 2, 3, 4, 5]);
    assert_eq!(to_vec(Solution::reverse_k_group(h, 2)), vec![2, 1, 4, 3, 5]);
    println!("✓ 测试1通过: k=2");

    let h = create_list(&[1, 2, 3, 4, 5]);
    assert_eq!(to_vec(Solution::reverse_k_group(h, 3)), vec![3, 2, 1, 4, 5]);
    println!("✓ 测试2通过: k=3");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 分组翻转。每 k 个一组，翻转后连接，剩余不足 k 个保持原样。
//
// 图示：
//
//     head = 1 → 2 → 3 → 4 → 5, k = 2
//
//     ┌─────────────────────────────────────────┐
//     │  第1组: [1, 2] → 翻转 → [2, 1]         │
//     │  第2组: [3, 4] → 翻转 → [4, 3]         │
//     │  剩余: [5] → 保持                       │
//     │                                          │
//     │  结果: 2 → 1 → 4 → 3 → 5               │
//     └─────────────────────────────────────────┘
//
//     k = 3
//     ┌─────────────────────────────────────────┐
//     │  第1组: [1, 2, 3] → 翻转 → [3, 2, 1]  │
//     │  剩余: [4, 5] → 保持（不足k个）        │
//     │                                          │
//     │  结果: 3 → 2 → 1 → 4 → 5               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)

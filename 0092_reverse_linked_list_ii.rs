// LeetCode 92. 反转链表 II (Reverse Linked List II)
//
// 题目描述：
// 给你单链表的头指针 head 和两个整数 left 和 right，其中 left <= right。
// 请你反转从位置 left 到位置 right 的链表节点，返回反转后的链表。
//
// 示例：
// 输入：head = [1,2,3,4,5], left = 2, right = 4
// 输出：[1,4,3,2,5]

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
    pub fn reverse_between(
        head: Option<Box<ListNode>>,
        left: i32,
        right: i32,
    ) -> Option<Box<ListNode>> {
        if head.is_none() || left == right {
            return head;
        }

        let mut dummy = ListNode::new(0);
        dummy.next = head;

        // prev: left 位置的前一个节点
        let mut prev = &mut dummy;
        for _ in 0..(left - 1) {
            prev = prev.next.as_mut().unwrap();
        }

        // current 一开始指向 left 位置的节点
        let mut current = prev.next.take();

        // 取出 [left, right] 段并反转
        let mut rev: Option<Box<ListNode>> = None;
        for _ in 0..(right - left + 1) {
            let mut node = current.take().unwrap();
            current = node.next.take();
            node.next = rev.take();
            rev = Some(node);
        }

        // rev 尾部接上剩余部分
        let mut tail = rev.as_mut().unwrap();
        while tail.next.is_some() {
            tail = tail.next.as_mut().unwrap();
        }
        tail.next = current;

        prev.next = rev.take();
        dummy.next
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
    assert_eq!(to_vec(Solution::reverse_between(h, 2, 4)), vec![1, 4, 3, 2, 5]);
    println!("✓ 测试1通过: 反转位置2到4");

    let h = create_list(&[5]);
    assert_eq!(to_vec(Solution::reverse_between(h, 1, 1)), vec![5]);
    println!("✓ 测试2通过: 单节点");

    let h = create_list(&[1, 2, 3]);
    assert_eq!(to_vec(Solution::reverse_between(h, 1, 3)), vec![3, 2, 1]);
    println!("✓ 测试3通过: 反转全部");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 找到反转区间的前一个节点，然后逐个将节点插入到反转位置。
//
// 图示：
//
//     head = 1 → 2 → 3 → 4 → 5, left=2, right=4
//
//     ┌─────────────────────────────────────────┐
//     │  prev 指向位置1: 1                      │
//     │  current 指向位置2: 2                   │
//     │                                          │
//     │  反转过程（3次操作）：                   │
//     │                                          │
//     │  1→2→3→4→5 → 1→3→2→4→5                 │
//     │  1→3→2→4→5 → 1→4→3→2→5                 │
//     │                                          │
//     │  结果: 1 → 4 → 3 → 2 → 5               │
//     └─────────────────────────────────────────┘
//
//     详细步骤：
//     ┌─────────────────────────────────────────┐
//     │  步骤1: 把3插到2前面                    │
//     │  prev(1) → 3 → 2 → 4 → 5              │
//     │                                          │
//     │  步骤2: 把4插到3前面                    │
//     │  prev(1) → 4 → 3 → 2 → 5              │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
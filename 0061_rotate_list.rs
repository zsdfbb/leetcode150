// LeetCode 61. 旋转链表 (Rotate List)
//
// 题目描述：
// 给你一个链表的头节点 head，旋转链表，将链表每个节点向右移动 k 个位置。
//
// 示例：
// 输入：head = [1,2,3,4,5], k = 2
// 输出：[4,5,1,2,3]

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
    pub fn rotate_right(head: Option<Box<ListNode>>, k: i32) -> Option<Box<ListNode>> {
        match &head {
            None => return None,
            Some(n) if n.next.is_none() || k == 0 => return head,
            _ => {}
        }

        // 计算链表长度
        let mut len = 0;
        let mut cur = &head;
        while let Some(node) = cur {
            len += 1;
            cur = &node.next;
        }

        let k = k % len;
        if k == 0 {
            return head;
        }

        // 在第 (len - k) 个节点后断开，把前面部分接到后半部分的末尾
        let split = len - k;
        let mut head = head;
        let mut cur = &mut head;
        for _ in 1..split {
            cur = &mut cur.as_mut().unwrap().next;
        }
        // cur 指向新尾节点，取下后半段作为新头
        let mut new_head = cur.as_mut().unwrap().next.take();

        // 把原 head 整段接到 new_head 链的末尾
        let mut tail = &mut new_head;
        while let Some(node) = tail {
            tail = &mut node.next;
        }
        *tail = head;

        new_head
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
    assert_eq!(to_vec(Solution::rotate_right(create_list(&[1, 2, 3, 4, 5]), 2)), vec![4, 5, 1, 2, 3]);
    println!("✓ 测试1通过: [1,2,3,4,5], k=2");

    assert_eq!(to_vec(Solution::rotate_right(create_list(&[0, 1, 2]), 4)), vec![2, 0, 1]);
    println!("✓ 测试2通过: [0,1,2], k=4");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 成环后断开。先连成环，再找新的断开位置。
//
// 图示：
//
//     head = 1 → 2 → 3 → 4 → 5, k = 2
//
//     ┌─────────────────────────────────────────┐
//     │  第1步：连成环                          │
//     │  1 → 2 → 3 → 4 → 5 → 1 (环)          │
//     │                                          │
//     │  第2步：找新尾节点                       │
//     │  length = 5, k = 2                      │
//     │  新尾在位置 5-2-1 = 2 (节点3)          │
//     │                                          │
//     │  第3步：断开                            │
//     │  1 → 2 → 3 → 4 → 5                     │
//     │              ↑     ↓                     │
//     │              └─────┘ (新头=4)           │
//     │                                          │
//     │  结果: 4 → 5 → 1 → 2 → 3               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
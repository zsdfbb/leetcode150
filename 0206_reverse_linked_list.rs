// LeetCode 206. 反转链表 (Reverse Linked List)
//
// 题目描述：
// 给你单链表的头节点 head，请你反转链表，并返回反转后的链表。
//
// 示例：
// 输入：head = [1,2,3,4,5]
// 输出：[5,4,3,2,1]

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
    pub fn reverse_list(mut head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut prev = None;
        let mut cur = head.take();

        while let Some(mut node) = cur {
            cur = node.next.take();
            node.next = prev;
            prev = Some(node);
        }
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
    // 测试1
    let head = create_list(&[1, 2, 3, 4, 5]);
    assert_eq!(to_vec(Solution::reverse_list(head)), vec![5, 4, 3, 2, 1]);
    println!("✓ 测试1通过: [1,2,3,4,5] -> [5,4,3,2,1]");

    // 测试2
    let head = create_list(&[1, 2]);
    assert_eq!(to_vec(Solution::reverse_list(head)), vec![2, 1]);
    println!("✓ 测试2通过: [1,2] -> [2,1]");

    // 测试3
    assert_eq!(Solution::reverse_list(None), None);
    println!("✓ 测试3通过: None -> None");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 逐个反转指针方向。维护 prev、current、next 三个指针。
//
// 图示：
//
//     head = 1 → 2 → 3 → 4 → 5
//
//     ┌─────────────────────────────────────────┐
//     │  初始: prev=None, current=1            │
//     │                                          │
//     │  步骤1:                                 │
//     │  next = 2                               │
//     │  1 → None                               │
//     │  prev=1, current=2                      │
//     │                                          │
//     │  步骤2:                                 │
//     │  next = 3                               │
//     │  2 → 1 → None                           │
//     │  prev=2, current=3                      │
//     │                                          │
//     │  步骤3:                                 │
//     │  next = 4                               │
//     │  3 → 2 → 1 → None                       │
//     │  prev=3, current=4                      │
//     │                                          │
//     │  步骤4:                                 │
//     │  next = 5                               │
//     │  4 → 3 → 2 → 1 → None                   │
//     │  prev=4, current=5                      │
//     │                                          │
//     │  步骤5:                                 │
//     │  next = None                            │
//     │  5 → 4 → 3 → 2 → 1 → None               │
//     │  prev=5, current=None                   │
//     │                                          │
//     │  返回 prev=5                            │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
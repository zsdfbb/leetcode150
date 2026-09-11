// LeetCode 23. 合并K个升序链表 (Merge k Sorted Lists)
//
// 题目描述：
// 给你一个链表数组，每个链表都已经按升序排列。请你将所有链表合并到一个升序链表中。
//
// 示例：
// 输入：lists = [[1,4,5],[1,3,4],[2,6]]
// 输出：[1,1,2,3,4,4,5,6]

use std::collections::BinaryHeap;
use std::cmp::Ordering;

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

// 堆元素：按 val 升序出堆（idx 用于打破相等时的顺序，保证唯一）
struct HeapNode {
    val: i32,
    idx: usize,
    node: Option<Box<ListNode>>,
}

impl PartialEq for HeapNode {
    fn eq(&self, other: &Self) -> bool {
        self.val == other.val && self.idx == other.idx
    }
}
impl Eq for HeapNode {}
impl PartialOrd for HeapNode {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}
impl Ord for HeapNode {
    fn cmp(&self, other: &Self) -> Ordering {
        // 反向比较：让 BinaryHeap（大顶堆）变成小顶堆
        other.val.cmp(&self.val).then(other.idx.cmp(&self.idx))
    }
}

struct Solution;

impl Solution {
    pub fn merge_k_lists(lists: Vec<Option<Box<ListNode>>>) -> Option<Box<ListNode>> {
        let mut heap: BinaryHeap<HeapNode> = BinaryHeap::new();
        let mut idx = 0usize;

        for node in lists {
            if let Some(n) = node {
                heap.push(HeapNode { val: n.val, idx, node: Some(n) });
                idx += 1;
            }
        }

        let mut dummy = ListNode::new(0);
        let mut tail = &mut dummy;

        while let Some(h) = heap.pop() {
            let mut node = h.node.unwrap();
            let next = node.next.take();
            if let Some(nn) = next {
                heap.push(HeapNode { val: nn.val, idx, node: Some(nn) });
                idx += 1;
            }
            tail.next = Some(node);
            tail = tail.next.as_mut().unwrap();
        }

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
    let lists = vec![
        create_list(&[1, 4, 5]),
        create_list(&[1, 3, 4]),
        create_list(&[2, 6]),
    ];
    let merged = Solution::merge_k_lists(lists);
    assert_eq!(to_vec(merged), vec![1, 1, 2, 3, 4, 4, 5, 6]);
    println!("✓ 测试1通过: 合并3个链表");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 使用最小堆维护K个链表的当前头节点，每次弹出最小值，然后将该链表的下一个节点入堆。
//
// 图示：
//
//     lists = [[1,4,5], [1,3,4], [2,6]]
//
//     ┌─────────────────────────────────────────┐
//     │  初始堆：                               │
//     │  [(1, 0, node1), (1, 1, node2), (2, 2, node3)]│
//     │                                          │
//     │  弹出 (1, 0) → 结果: [1]               │
//     │  堆: [(1, 1), (2, 2), (4, 0)]          │
//     │                                          │
//     │  弹出 (1, 1) → 结果: [1, 1]            │
//     │  堆: [(2, 2), (3, 1), (4, 0)]          │
//     │                                          │
//     │  弹出 (2, 2) → 结果: [1, 1, 2]         │
//     │  堆: [(3, 1), (4, 0), (6, 2)]          │
//     │                                          │
//     │  弹出 (3, 1) → 结果: [1, 1, 2, 3]     │
//     │  堆: [(4, 0), (4, 1), (6, 2)]          │
//     │                                          │
//     │  弹出 (4, 0) → 结果: [1, 1, 2, 3, 4]  │
//     │  堆: [(4, 1), (5, 0), (6, 2)]          │
//     │                                          │
//     │  ... 继续直到堆为空                      │
//     │                                          │
//     │  最终结果: [1, 1, 2, 3, 4, 4, 5, 6]    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(N log K)，N是所有节点总数，K是链表数
// 空间复杂度：O(K)，堆的大小

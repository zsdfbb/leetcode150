// LeetCode 21. 合并两个有序链表 (Merge Two Sorted Lists)
//
// 题目描述：
// 将两个升序链表合并为一个新的升序链表并返回。新链表是通过拼接给定的两个链表的所有节点组成的。
//
// 示例：
// 输入：l1 = [1,2,4], l2 = [1,3,4]
// 输出：[1,1,2,3,4,4]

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
    pub fn merge_two_lists(
        list1: Option<Box<ListNode>>,
        list2: Option<Box<ListNode>>,
    ) -> Option<Box<ListNode>> {
        let mut dummy = ListNode::new(0);
        let mut tail = &mut dummy;
        let (mut l1, mut l2) = (list1, list2);
        loop {
            match (l1, l2) {
                (Some(mut n1), Some(mut n2)) => {
                    if n1.val <= n2.val {
                        l1 = n1.next.take();
                        tail.next = Some(n1);
                        tail = tail.next.as_mut().unwrap();
                        l2 = Some(n2);
                    } else {
                        l2 = n2.next.take();
                        tail.next = Some(n2);
                        tail = tail.next.as_mut().unwrap();
                        l1 = Some(n1);
                    }
                }
                (remaining, None) => {
                    tail.next = remaining;
                    break;
                }
                (None, remaining) => {
                    tail.next = remaining;
                    break;
                }
            }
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
    let l1 = create_list(&[1, 2, 4]);
    let l2 = create_list(&[1, 3, 4]);
    let merged = Solution::merge_two_lists(l1, l2);
    assert_eq!(to_vec(merged), vec![1, 1, 2, 3, 4, 4]);
    println!("✓ 测试1通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针，每次选较小的节点接到结果链表。
//
// 图示：
//
//     l1: 1 → 2 → 4
//     l2: 1 → 3 → 4
//
//     ┌─────────────────────────────────────────┐
//     │  比较 1 和 1 → 选 l1 的 1             │
//     │  比较 2 和 1 → 选 l2 的 1             │
//     │  比较 2 和 3 → 选 l1 的 2             │
//     │  比较 4 和 3 → 选 l2 的 3             │
//     │  比较 4 和 4 → 选 l1 的 4             │
//     │  l2 剩余 4 → 接上                     │
//     │                                          │
//     │  结果: 1→1→2→3→4→4                     │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(m + n)
// 空间复杂度：O(1)
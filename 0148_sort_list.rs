// LeetCode 148. 排序链表 (Sort List)
//
// 题目描述：
// 给你链表的头结点 head，请将其按升序排列并返回排序后的链表。要求 O(n log n) 时间复杂度。
//
// 示例：
// 输入：head = [4,2,1,3]
// 输出：[1,2,3,4]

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
    pub fn sort_list(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let len = length(&head);
        if len <= 1 {
            return head;
        }
        // 走到中点并把链表切成左右两半
        let mut head = head;
        let mut cur = &mut head;
        for _ in 0..len / 2 - 1 {
            cur = &mut cur.as_mut().unwrap().next;
        }
        let right = cur.as_mut().unwrap().next.take();

        let left = Self::sort_list(head);
        let right = Self::sort_list(right);
        Self::merge(left, right)
    }

    fn merge(
        mut left: Option<Box<ListNode>>,
        mut right: Option<Box<ListNode>>,
    ) -> Option<Box<ListNode>> {
        let mut dummy = ListNode::new(0);
        let mut tail = &mut dummy;
        loop {
            match (left, right) {
                (Some(mut a), Some(mut b)) => {
                    if a.val <= b.val {
                        left = a.next.take();
                        tail.next = Some(a);
                        right = Some(b);
                    } else {
                        right = b.next.take();
                        tail.next = Some(b);
                        left = Some(a);
                    }
                    tail = tail.next.as_mut().unwrap();
                }
                (rest, None) => {
                    tail.next = rest;
                    break;
                }
                (None, rest) => {
                    tail.next = rest;
                    break;
                }
            }
        }
        dummy.next
    }
}

fn length(head: &Option<Box<ListNode>>) -> usize {
    let mut n = 0;
    let mut cur = head;
    while let Some(node) = cur {
        n += 1;
        cur = &node.next;
    }
    n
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
    assert_eq!(
        to_vec(Solution::sort_list(create_list(&[4, 2, 1, 3]))),
        vec![1, 2, 3, 4]
    );
    println!("✓ 测试1通过: [4,2,1,3] -> [1,2,3,4]");

    assert_eq!(
        to_vec(Solution::sort_list(create_list(&[3, 2, 4, 5, 1]))),
        vec![1, 2, 3, 4, 5]
    );
    println!("✓ 测试2通过: [3,2,4,5,1] -> [1,2,3,4,5]");

    assert_eq!(to_vec(Solution::sort_list(create_list(&[1]))), vec![1]);
    println!("✓ 测试3通过: 单节点");

    assert_eq!(to_vec(Solution::sort_list(None)), Vec::<i32>::new());
    println!("✓ 测试4通过: 空链表");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 归并排序：找中点，递归排序左右，合并两个有序链表。
//
// 图示：
//
//     head = [4, 2, 1, 3]
//
//     ┌─────────────────────────────────────────┐
//     │  求链表长度, 走到中点切成两半          │
//     │  [4, 2] 和 [1, 3]                      │
//     │                                          │
//     │  递归排序左: [4,2] → [2,4]             │
//     │  递归排序右: [1,3] → [1,3]             │
//     │                                          │
//     │  合并: [2,4] 与 [1,3]                  │
//     │  2>1 →取1, 2<3 →取2, 4>3 →取3, 4      │
//     │  结果: [1, 2, 3, 4]                    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n log n)
// 空间复杂度：O(log n)，递归调用栈深度
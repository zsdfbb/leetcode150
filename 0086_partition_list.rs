// LeetCode 86. 分隔链表 (Partition List)
//
// 题目描述：
// 给你一个链表的头节点 head 和一个特定值 x，请你对链表进行分隔，
// 使得所有小于 x 的节点都出现在大于或等于 x 的节点之前。
// 你应当保留两个分区中每个节点的初始相对位置。
//
// 示例：
// 输入：head = [1,4,3,2,5,2], x = 3
// 输出：[1,2,2,4,3,5]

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
    pub fn partition(head: Option<Box<ListNode>>, x: i32) -> Option<Box<ListNode>> {
        let mut small_dummy = ListNode::new(0);
        let mut large_dummy = ListNode::new(0);
        let mut head = head;

        {
            let mut small = &mut small_dummy;
            let mut large = &mut large_dummy;

            while let Some(mut node) = head {
                head = node.next.take();
                if node.val < x {
                    small.next = Some(node);
                    small = small.next.as_mut().unwrap();
                } else {
                    large.next = Some(node);
                    large = large.next.as_mut().unwrap();
                }
            }
        }

        // 找到 small 链表的尾部，拼接 large 链表（large 尾已是 NULL）
        let mut tail = &mut small_dummy;
        while tail.next.is_some() {
            tail = tail.next.as_mut().unwrap();
        }
        tail.next = large_dummy.next.take();

        small_dummy.next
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
    let h = create_list(&[1, 4, 3, 2, 5, 2]);
    assert_eq!(to_vec(Solution::partition(h, 3)), vec![1, 2, 2, 4, 3, 5]);
    println!("✓ 测试1通过: [1,4,3,2,5,2], x=3");

    let h = create_list(&[2, 1]);
    assert_eq!(to_vec(Solution::partition(h, 2)), vec![1, 2]);
    println!("✓ 测试2通过: [2,1], x=2");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 创建两个链表：一个存小于 x 的节点，一个存大于等于 x 的节点，最后拼接。
//
// 图示：
//
//     head = 1 → 4 → 3 → 2 → 5 → 2, x = 3
//
//     ┌─────────────────────────────────────────┐
//     │  small: 1 → 2 → 2                       │
//     │  large: 4 → 3 → 5                       │
//     │                                          │
//     │  连接: 1 → 2 → 2 → 4 → 3 → 5           │
//     └─────────────────────────────────────────┘
//
//     遍历过程：
//     ┌─────────────────────────────────────────┐
//     │  1 < 3 → small: 1                       │
//     │  4 >= 3 → large: 4                      │
//     │  3 >= 3 → large: 4 → 3                  │
//     │  2 < 3 → small: 1 → 2                   │
//     │  5 >= 3 → large: 4 → 3 → 5              │
//     │  2 < 3 → small: 1 → 2 → 2               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
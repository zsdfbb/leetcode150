// LeetCode 19. 删除链表的倒数第 N 个结点 (Remove Nth Node From End of List)
//
// 题目描述：
// 给你一个链表，删除链表的倒数第 n 个结点，并且返回链表的头结点。
//
// 示例：
// 输入：head = [1,2,3,4,5], n = 2
// 输出：[1,2,3,5]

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
    pub fn remove_nth_from_end(head: Option<Box<ListNode>>, n: i32) -> Option<Box<ListNode>> {
        let n = n as usize;

        // 先求链表长度
        let mut len = 0;
        let mut cur = &head;
        while let Some(node) = cur {
            len += 1;
            cur = &node.next;
        }

        // walk 到待删除节点的前一个位置
        let walk = len - n;
        let mut dummy = Box::new(ListNode::new(0));
        dummy.next = head;
        let mut cur = &mut dummy;
        for _ in 0..walk {
            cur = cur.next.as_mut().unwrap();
        }

        let next = cur.next.take();
        cur.next = next.and_then(|node| node.next);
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
    let head = create_list(&[1, 2, 3, 4, 5]);
    let r = Solution::remove_nth_from_end(head, 2);
    assert_eq!(to_vec(r), vec![1, 2, 3, 5]);
    println!("✓ 测试1通过: 删除倒数第2个");

    let head = create_list(&[1]);
    let r = Solution::remove_nth_from_end(head, 1);
    assert_eq!(to_vec(r), Vec::<i32>::new());
    println!("✓ 测试2通过: 删除唯一节点");

    let head = create_list(&[1, 2]);
    let r = Solution::remove_nth_from_end(head, 1);
    assert_eq!(to_vec(r), vec![1]);
    println!("✓ 测试3通过: 删除倒数第1个");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针。快指针先走 n+1 步，然后一起走，快指针到末尾时慢指针在要删除节点的前一个。
// （Rust 版因所有权限制改用"先求长度 + 定位前驱"的等价两遍扫描实现，效果一致）
//
// 图示：
//
//     head = 1 → 2 → 3 → 4 → 5, n = 2
//
//     ┌─────────────────────────────────────────┐
//     │  初始: slow=dummy, fast=dummy           │
//     │  fast 先走 n+1=3 步                     │
//     │                                          │
//     │  slow: dummy(0)                         │
//     │  fast: 3                                │
//     │                                          │
//     │  一起走直到 fast=None                   │
//     │  slow: 3 (要删除节点的前一个)           │
//     │  fast: None                              │
//     │                                          │
//     │  slow.next = slow.next.next             │
//     │  删除节点 4                              │
//     │  结果: 1 → 2 → 3 → 5                   │
//     └─────────────────────────────────────────┘
//
// 为什么快指针先走 n+1 步？
// - 这样当 fast 到末尾时，slow 恰好在要删除节点的前一个位置
// - 方便直接删除
//
// 时间复杂度：O(L)
// 空间复杂度：O(1)
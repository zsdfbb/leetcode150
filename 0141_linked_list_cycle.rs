// LeetCode 141. 环形链表 (Linked List Cycle)
//
// 题目描述：
// 给你一个链表的头节点 head，判断链表中是否有环。
// 如果链表中存在环，则返回 true；否则返回 false。
//
// 示例：
// 输入：head = [3,2,0,-4], pos = 1
// 输出：true

use std::rc::Rc;
use std::cell::RefCell;

// 用 Rc<RefCell> 允许节点被共享，从而构造出环
#[derive(Debug)]
struct ListNode {
    val: i32,
    next: Option<Rc<RefCell<ListNode>>>,
}

impl ListNode {
    fn new(val: i32) -> Self {
        ListNode { val, next: None }
    }
}

struct Solution;

impl Solution {
    pub fn has_cycle(head: Option<Rc<RefCell<ListNode>>>) -> bool {
        let mut slow = head.clone();
        let mut fast = head.clone();

        // 快指针每次走两步，慢指针走一步；用 Rc::ptr_eq 判断是否相遇
        while let Some(f) = fast {
            let f1 = f.borrow().next.clone();
            let f2 = f1.as_ref().and_then(|n| n.borrow().next.clone());
            let s1 = slow.as_ref().and_then(|n| n.borrow().next.clone());
            fast = f2;
            slow = s1;
            if let (Some(a), Some(b)) = (&slow, &fast) {
                if Rc::ptr_eq(a, b) {
                    return true;
                }
            }
        }

        false
    }
}

fn main() {
    // 测试1: 3 → 2 → 0 → -4 → (回到2) 成环
    let n3 = Rc::new(RefCell::new(ListNode::new(3)));
    let n2 = Rc::new(RefCell::new(ListNode::new(2)));
    let n0 = Rc::new(RefCell::new(ListNode::new(0)));
    let n_4 = Rc::new(RefCell::new(ListNode::new(-4)));
    n3.borrow_mut().next = Some(n2.clone());
    n2.borrow_mut().next = Some(n0.clone());
    n0.borrow_mut().next = Some(n_4.clone());
    n_4.borrow_mut().next = Some(n2.clone()); // 成环

    assert_eq!(Solution::has_cycle(Some(n3.clone())), true);
    println!("✓ 测试1通过: 有环");

    // 测试2: 单个节点，无环
    let only = Rc::new(RefCell::new(ListNode::new(1)));
    assert_eq!(Solution::has_cycle(Some(only)), false);
    println!("✓ 测试2通过: 无环");

    // 测试3: 空链表
    assert_eq!(Solution::has_cycle(None), false);
    println!("✓ 测试3通过: 空链表");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 快慢指针。如果有环，快指针终将追上慢指针。
//
// 图示：
//
//     3 → 2 → 0 → -4
//         ↑         │
//         └─────────┘
//
//     ┌─────────────────────────────────────────┐
//     │  slow: 3 → 2 → 0 → -4 → 2 → ...      │
//     │  fast: 3 → 0 → 2 → -4 → 0 → ...      │
//     │                                          │
//     │  在节点2相遇 → 有环                    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
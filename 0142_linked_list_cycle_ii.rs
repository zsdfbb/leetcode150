// LeetCode 142. 环形链表 II (Linked List Cycle II)
//
// 题目描述：
// 给定一个链表的头节点 head，返回链表开始入环的第一个节点。如果链表无环，则返回 null。
//
// 示例：
// 输入：head = [3,2,0,-4], pos = 1
// 输出：tail connects to node index 1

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
    pub fn detect_cycle(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        // 用裸指针做 Floyd 判圈, 避免 Box 所有权无法表达环的共享结构
        let start = head
            .as_deref()
            .map(|n| n as *const ListNode)
            .unwrap_or(std::ptr::null());
        // 泄漏输入: 输入可能是环结构, 无法被正常释放
        std::mem::forget(head);

        if start.is_null() {
            return None;
        }
        let mut slow = start;
        let mut fast = start;
        loop {
            let s1 = next_ptr(slow);
            let f1 = next_ptr(fast);
            if f1.is_null() {
                return None;
            }
            let f2 = next_ptr(f1);
            if f2.is_null() {
                return None;
            }
            slow = s1;
            fast = f2;
            if slow == fast {
                break;
            }
        }
        // 第2阶段: slow 从头开始, fast 从相遇点开始, 再次相遇即环入口
        let mut p = start;
        let mut q = slow;
        while p != q {
            p = next_ptr(p);
            q = next_ptr(q);
        }
        unsafe { Some(Box::from_raw(p as *mut ListNode)) }
    }
}

// 取节点的 next 指针地址(null 表示末尾)
fn next_ptr(p: *const ListNode) -> *const ListNode {
    if p.is_null() {
        return std::ptr::null();
    }
    unsafe {
        (*p)
            .next
            .as_ref()
            .map(|b| b.as_ref() as *const ListNode)
            .unwrap_or(std::ptr::null())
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

// 构造带环链表, 返回 (链表 Box, 环入口地址)。
// Box 无法表达环, 因此用裸指针接线; 原链整体泄漏, 避免重复释放。
fn make_cyclic(arr: &[i32], pos: usize) -> (Option<Box<ListNode>>, *const ListNode) {
    let mut head = create_list(arr);
    let mut ptrs: Vec<*mut ListNode> = Vec::new();
    let mut cur = head.as_deref_mut();
    while let Some(n) = cur {
        ptrs.push(n as *mut ListNode);
        cur = n.next.as_deref_mut();
    }
    let entry = ptrs[pos];
    let tail = *ptrs.last().unwrap();
    unsafe {
        (*tail).next = Some(Box::from_raw(entry));
    }
    std::mem::forget(head); // 泄漏原链, 避免 entry 被双重释放
    let head_box = unsafe { Some(Box::from_raw(ptrs[0])) };
    (head_box, entry as *const ListNode)
}

fn main() {
    // 测试1: 环 [3,2,0,-4] 入口在 pos=1 (节点2)
    let (h, entry) = make_cyclic(&[3, 2, 0, -4], 1);
    let ret = Solution::detect_cycle(h);
    let rp = ret.as_deref().map(|n| n as *const ListNode).unwrap();
    assert_eq!(rp, entry);
    std::mem::forget(ret); // 环结构不可安全释放, 直接泄漏
    println!("✓ 测试1通过: 环入口 = 节点2");

    // 测试2: 单节点无环
    let ret2 = Solution::detect_cycle(create_list(&[1]));
    assert!(ret2.is_none());
    println!("✓ 测试2通过: 无环返回 None");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// Floyd判圈。找到相遇点后，让一个指针从头开始，一个从相遇点开始，再次相遇就是环入口。
//
// 图示：
//
//     3 → 2 → 0 → -4
//         ↑         │
//         └─────────┘
//
//     ┌─────────────────────────────────────────┐
//     │  第1阶段: 找相遇点                     │
//     │  slow: 3→2→0→-4→2                     │
//     │  fast: 3→0→2→-4→0→2                   │
//     │  在节点2相遇                            │
//     │                                          │
//     │  第2阶段: 找环入口                     │
//     │  slow从head: 3→2                       │
//     │  fast从相遇点: 2                       │
//     │  在节点2相遇 → 环入口                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
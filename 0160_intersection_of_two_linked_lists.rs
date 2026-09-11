// LeetCode 160. 相交链表 (Intersection of Two Linked Lists)
//
// 题目描述：
// 给你两个单链表的头节点 headA 和 headB，请你找出并返回两个单链表相交的起始节点。如果不存在相交节点，返回 null。
//
// 示例：
// 输入：intersectVal = 8, listA = [4,1,8,4,5], listB = [5,6,1,8,4,5]
// 输出：Intersected at '8'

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
    pub fn get_intersection_node(
        head_a: Option<Box<ListNode>>,
        head_b: Option<Box<ListNode>>,
    ) -> Option<Box<ListNode>> {
        // 用裸指针做双指针扫描, 避免 Box 所有权无法表达两个链共享同一段尾巴的结构
        let start_a = head_a.as_deref().map(|n| n as *const ListNode).unwrap_or(std::ptr::null());
        let start_b = head_b.as_deref().map(|n| n as *const ListNode).unwrap_or(std::ptr::null());
        // 输入链表交由裸指针扫描; 原链整体泄漏, 避免重复释放
        std::mem::forget(head_a);
        std::mem::forget(head_b);

        if start_a.is_null() || start_b.is_null() {
            return None;
        }
        let mut a = start_a;
        let mut b = start_b;
        while a != b {
            // 与 Python `a = a.next if a else headB` 完全等价的步进逻辑
            let a_was_null = a.is_null();
            a = if a_was_null { start_b } else { next_ptr(a) };
            let b_was_null = b.is_null();
            b = if b_was_null { start_a } else { next_ptr(b) };
        }
        if a.is_null() {
            return None;
        }
        unsafe { Some(Box::from_raw(a as *mut ListNode)) }
    }
}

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

// 取链表最后一个节点的 next 槽位地址 (裸指针)
fn last_next_slot(head: &Option<Box<ListNode>>) -> *mut Option<Box<ListNode>> {
    let mut node = head.as_ref().map(|b| b.as_ref() as *const ListNode).unwrap();
    unsafe {
        loop {
            if (*node).next.is_none() {
                return std::ptr::addr_of_mut!((*(node as *mut ListNode)).next);
            }
            node = (*node).next.as_ref().map(|b| b.as_ref() as *const ListNode).unwrap();
        }
    }
}

// 构造两个共享同一公共尾巴的链表, 返回 (headA, headB, 交点地址)。
// Box 无法表达共享, 因此公共尾巴先泄漏, 再被 a/b 两个链用裸指针共同接线;
// 原链整体泄漏, 避免重复释放。
fn make_intersection(
    a_prefix: &[i32],
    b_prefix: &[i32],
    common: &[i32],
) -> (Option<Box<ListNode>>, Option<Box<ListNode>>, *const ListNode) {
    let common_tail = create_list(common);
    let common_ptr = common_tail.as_ref().map(|b| b.as_ref() as *const ListNode).unwrap();
    std::mem::forget(common_tail);

    let head_a = create_list(a_prefix);
    let head_b = create_list(b_prefix);
    unsafe {
        *last_next_slot(&head_a) = Some(Box::from_raw(common_ptr as *mut ListNode));
        *last_next_slot(&head_b) = Some(Box::from_raw(common_ptr as *mut ListNode));
    }
    (head_a, head_b, common_ptr)
}

fn main() {
    // 测试1: A = [4,1] + [8,4,5], B = [5,6,1] + [8,4,5], 交点 = 节点8
    let (ha, hb, entry) = make_intersection(&[4, 1], &[5, 6, 1], &[8, 4, 5]);
    let ret = Solution::get_intersection_node(ha, hb);
    let rp = ret.as_deref().map(|n| n as *const ListNode).unwrap();
    assert_eq!(rp, entry);
    std::mem::forget(ret); // 共享结构不可安全释放, 直接泄漏
    println!("✓ 测试1通过: 交点 = 节点8");

    // 测试2: 不相交, 返回 None
    let ret2 = Solution::get_intersection_node(create_list(&[2, 3]), create_list(&[1, 4, 5]));
    assert!(ret2.is_none());
    println!("✓ 测试2通过: 无交点返回 None");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针。两个指针分别遍历两个链表，到末尾后切换到另一个链表头，相遇点即为交点。
//
// 图示：
//
//     A: 4 → 1 → 8 → 4 → 5
//     B: 5 → 6 → 1 → 8 → 4 → 5
//
//     ┌─────────────────────────────────────────┐
//     │  a: 4→1→8→4→5→null→5→6→1→8            │
//     │  b: 5→6→1→8→4→5→null→4→1→8            │
//     │                                          │
//     │  在节点 8 相遇                          │
//     │                                          │
//     │  为什么有效？                           │
//     │  a 走的距离 = A + 交点 + B尾部         │
//     │  b 走的距离 = B + 交点 + A尾部         │
//     │  距离相同，所以一定相遇                 │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(m + n)
// 空间复杂度：O(1)
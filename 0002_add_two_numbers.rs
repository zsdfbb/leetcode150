// LeetCode 2. 两数相加 (Add Two Numbers)
//
// 题目描述：
// 给你两个非空链表，表示两个非负整数。它们每位数字都是按逆序存储的，
// 并且每个节点只能存储一位数字。请你将两个数相加，并以相同形式返回一个表示和的链表。
//
// 示例：
// 输入：l1 = [2,4,3], l2 = [5,6,4]
// 输出：[7,0,8]
// 解释：342 + 465 = 807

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
    pub fn add_two_numbers(
        l1: Option<Box<ListNode>>,
        l2: Option<Box<ListNode>>,
    ) -> Option<Box<ListNode>> {
        let mut dummy = ListNode::new(0);
        let mut tail = &mut dummy;
        let (mut l1, mut l2) = (l1, l2);
        let mut carry = 0;

        while l1.is_some() || l2.is_some() || carry != 0 {
            let v1 = l1.as_ref().map_or(0, |n| n.val);
            let v2 = l2.as_ref().map_or(0, |n| n.val);
            let sum = v1 + v2 + carry;
            carry = sum / 10;
            tail.next = Some(Box::new(ListNode::new(sum % 10)));
            tail = tail.next.as_mut().unwrap();
            l1 = l1.and_then(|n| n.next);
            l2 = l2.and_then(|n| n.next);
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
    let l1 = create_list(&[2, 4, 3]);
    let l2 = create_list(&[5, 6, 4]);
    let r = Solution::add_two_numbers(l1, l2);
    assert_eq!(to_vec(r), vec![7, 0, 8]);
    println!("✓ 测试1通过: [2,4,3] + [5,6,4] = [7,0,8]");

    let l1 = create_list(&[9, 9, 9]);
    let l2 = create_list(&[1]);
    let r = Solution::add_two_numbers(l1, l2);
    assert_eq!(to_vec(r), vec![0, 0, 0, 1]);
    println!("✓ 测试2通过: [9,9,9] + [1] = [0,0,0,1]");

    let l1 = create_list(&[9, 9, 9, 9, 9, 9, 9]);
    let l2 = create_list(&[9, 9, 9, 9]);
    let r = Solution::add_two_numbers(l1, l2);
    assert_eq!(to_vec(r), vec![8, 9, 9, 9, 0, 0, 0, 1]);
    println!("✓ 测试3通过: 不同长度链表");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 模拟加法运算，从最低位开始逐位相加，处理进位。
//
// 图示：
//
//     l1:    2 → 4 → 3    (表示 342)
//     l2:    5 → 6 → 4    (表示 465)
//
//     计算过程：
//     ┌──────────────────────────────────────┐
//     │  个位: 2 + 5 + 0(进位) = 7          │
//     │  写入 7，进位 0                       │
//     │                                      │
//     │  十位: 4 + 6 + 0(进位) = 10         │
//     │  写入 0，进位 1                       │
//     │                                      │
//     │  百位: 3 + 4 + 1(进位) = 8          │
//     │  写入 8，进位 0                       │
//     └──────────────────────────────────────┘
//
//     结果: 7 → 0 → 8    (表示 807)
//
// 算法步骤：
// 1. 创建哑节点（方便处理头节点）
// 2. 同时遍历两个链表
// 3. 对于每一对节点，计算 sum = val1 + val2 + carry
// 4. carry = sum / 10（进位）
// 5. 新节点的值 = sum % 10
// 6. 继续下一个节点，直到两个链表都为空且没有进位
//
// 边界情况：
// - 两个链表长度不同
// - 最后有进位
// - 一个链表为空
//
// 时间复杂度：O(max(m, n))，m 和 n 是两个链表的长度
// 空间复杂度：O(max(m, n))，结果链表的长度
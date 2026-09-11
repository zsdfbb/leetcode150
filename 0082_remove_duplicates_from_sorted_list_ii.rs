// LeetCode 82. 删除排序链表中的重复元素 II (Remove Duplicates from Sorted List II)
//
// 题目描述：
// 给定一个已排序的链表的头 head，删除原始链表中所有重复数字的节点，
// 只留下原始链表中没有重复出现的数字。返回已排序的链表。
//
// 示例：
// 输入：head = [1,2,3,3,4,4,5]
// 输出：[1,2,5]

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
    pub fn delete_duplicates(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut dummy = ListNode::new(0);
        dummy.next = head;
        let mut prev = &mut dummy;

        while prev.next.is_some() {
            // 检查当前节点与后继是否重复
            let is_dup = {
                let curr = prev.next.as_ref().unwrap();
                match &curr.next {
                    Some(nx) => curr.val == nx.val,
                    None => false,
                }
            };

            if is_dup {
                // 跳过所有值相同的节点
                let v = prev.next.as_ref().unwrap().val;
                while let Some(n) = &prev.next {
                    if n.val != v {
                        break;
                    }
                    prev.next = n.next.clone();
                }
            } else {
                prev = prev.next.as_mut().unwrap();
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
    let h = create_list(&[1, 2, 3, 3, 4, 4, 5]);
    assert_eq!(to_vec(Solution::delete_duplicates(h)), vec![1, 2, 5]);
    println!("✓ 测试1通过: [1,2,3,3,4,4,5] -> [1,2,5]");

    let h = create_list(&[1, 1, 1, 2, 3]);
    assert_eq!(to_vec(Solution::delete_duplicates(h)), vec![2, 3]);
    println!("✓ 测试2通过: [1,1,1,2,3] -> [2,3]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 使用哑节点和前驱指针，当发现重复值时跳过所有重复节点。
//
// 图示：
//
//     head = 1 → 2 → 3 → 3 → 4 → 4 → 5
//
//     加哑节点：
//     dummy → 1 → 2 → 3 → 3 → 4 → 4 → 5
//     prev   curr
//
//     ┌─────────────────────────────────────────┐
//     │  prev 指向 dummy                         │
//     │  检查 curr=1: 1 与 2 不同 → prev 后移   │
//     │  检查 curr=2: 2 与 3 不同 → prev 后移   │
//     │  检查 curr=3: 3 与 3 相同 → 跳过所有3   │
//     │    prev.next = curr.next (指向4)        │
//     │  检查 curr=4: 4 与 4 相同 → 跳过所有4   │
//     │    prev.next = curr.next (指向5)        │
//     │  检查 curr=5: 无后继 → prev 后移        │
//     │                                          │
//     │  结果: 1 → 2 → 5                        │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
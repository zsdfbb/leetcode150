// LeetCode 117. 填充每个节点的下一个右侧节点指针 II (Populating Next Right Pointers in Each Node II)
//
// 题目描述：
// 给定一个二叉树，填充它的每个 next 指针，让这个指针指向其下一个右侧节点。
// 如果找不到下一个右侧节点，则将 next 指针设置为 NULL。
//
// 示例：
// 输入：root = [1,2,3,4,5,null,7]
// 输出：[1,#,2,3,#,4,5,7,#]

use std::rc::Rc;
use std::cell::RefCell;
use std::collections::VecDeque;

// 注意: 此题节点带 next 指针(完全/非完全二叉树通用)
#[derive(Debug, PartialEq, Eq)]
pub struct Node {
    pub val: i32,
    pub left: Option<Rc<RefCell<Node>>>,
    pub right: Option<Rc<RefCell<Node>>>,
    pub next: Option<Rc<RefCell<Node>>>,
}

impl Node {
    #[inline]
    pub fn new(val: i32) -> Self {
        Node { val, left: None, right: None, next: None }
    }
}

struct Solution;

impl Solution {
    pub fn connect(root: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let mut queue: VecDeque<Rc<RefCell<Node>>> = VecDeque::new();
        if let Some(rc) = &root {
            queue.push_back(rc.clone());
        }

        while !queue.is_empty() {
            let size = queue.len();
            let mut prev: Option<Rc<RefCell<Node>>> = None;
            for _ in 0..size {
                let node = queue.pop_front().unwrap();
                {
                    let n = node.borrow();
                    if let Some(p) = &prev {
                        p.borrow_mut().next = Some(node.clone());
                    }
                    if let Some(l) = &n.left {
                        queue.push_back(l.clone());
                    }
                    if let Some(r) = &n.right {
                        queue.push_back(r.clone());
                    }
                }
                prev = Some(node);
            }
        }
        root
    }
}

fn main() {
    // 建树: root = [1,2,3,4,5,null,7]
    let node4 = Rc::new(RefCell::new(Node::new(4)));
    let node5 = Rc::new(RefCell::new(Node::new(5)));
    let node7 = Rc::new(RefCell::new(Node::new(7)));

    let mut n2 = Node::new(2);
    n2.left = Some(node4);
    n2.right = Some(node5);

    let mut n3 = Node::new(3);
    n3.right = Some(node7);

    let mut n1 = Node::new(1);
    n1.left = Some(Rc::new(RefCell::new(n2)));
    n1.right = Some(Rc::new(RefCell::new(n3)));

    let root = Some(Rc::new(RefCell::new(n1)));
    let r = Solution::connect(root.clone());
    assert_eq!(r, root.clone());

    assert!(root.clone().unwrap().borrow().next.is_none());

    // root.left.next.val == 3
    let left = root.clone().unwrap().borrow().left.clone().unwrap();
    {
        let lc = left.clone();
        assert_eq!(lc.borrow().next.as_ref().unwrap().borrow().val, 3);
    }

    // root.left.left.next.val == 5
    {
        let l = left.borrow();
        let l_left = l.left.clone().unwrap();
        assert_eq!(l_left.borrow().next.as_ref().unwrap().borrow().val, 5);
    }

    // root.left.right.next.val == 7
    {
        let l = left.borrow();
        let l_right = l.right.clone().unwrap();
        assert_eq!(l_right.borrow().next.as_ref().unwrap().borrow().val, 7);
    }

    println!("✓ 测试通过!");
    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 层序遍历，每层节点用 next 指针连接。
// LeetCode 232. 用栈实现队列 (Implement Queue using Stacks)
//
// 题目描述：
// 请你仅使用两个栈实现先入先出队列。队列应当支持一般队列支持的所有操作。
// 实现 MyQueue 类：push, pop, peek, empty。
//
// 示例：
// 输入：["MyQueue", "push", "push", "peek", "pop", "empty"]
//      [[], [1], [2], [], [], []]
// 输出：[null, null, null, 1, 1, false]

struct MyQueue {
    stack_in: Vec<i32>,
    stack_out: Vec<i32>,
}

impl MyQueue {
    fn new() -> Self {
        MyQueue { stack_in: Vec::new(), stack_out: Vec::new() }
    }

    fn push(&mut self, x: i32) {
        self.stack_in.push(x);
    }

    fn transfer(&mut self) {
        if self.stack_out.is_empty() {
            while let Some(v) = self.stack_in.pop() {
                self.stack_out.push(v);
            }
        }
    }

    fn pop(&mut self) -> i32 {
        self.transfer();
        self.stack_out.pop().unwrap()
    }

    fn peek(&mut self) -> i32 {
        self.transfer();
        *self.stack_out.last().unwrap()
    }

    fn empty(&self) -> bool {
        self.stack_in.is_empty() && self.stack_out.is_empty()
    }
}

fn main() {
    let mut q = MyQueue::new();
    q.push(1);
    q.push(2);
    assert_eq!(q.peek(), 1);
    println!("✓ 测试1通过: peek == 1");

    assert_eq!(q.pop(), 1);
    println!("✓ 测试2通过: pop == 1");

    assert_eq!(q.empty(), false);
    println!("✓ 测试3通过: empty == false");

    assert_eq!(q.pop(), 2);
    assert_eq!(q.empty(), true);
    println!("✓ 测试4通过: 全部弹出后 empty == true");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 两个栈。输入栈负责接收，输出栈负责弹出。输出栈为空时将输入栈全部倒入。
//
// 图示：
//
//     push(1), push(2):
//
//     ┌─────────────────────────────────────────┐
//     │  stack_in: [1, 2]                      │
//     │  stack_out: []                         │
//     │                                          │
//     │  peek(): 倒入stack_out                 │
//     │  stack_in: []                          │
//     │  stack_out: [2, 1]                     │
//     │  peek = 1 (栈顶)                       │
//     │                                          │
//     │  pop(): 弹出1                          │
//     │  stack_out: [2]                        │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：push O(1), pop/peek 均摊 O(1)
// 空间复杂度：O(n)
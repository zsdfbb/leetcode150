// LeetCode 155. 最小栈 (Min Stack)
//
// 题目描述：
// 设计一个支持 push，pop，top 操作，并能在常数时间内检索到最小元素的栈。
// 实现 MinStack：push, pop, top, getMin。
//
// 示例：
// 输入：["MinStack","push","push","push","getMin","pop","top","getMin"]
//      [[],[-2],[0],[-3],[],[],[],[]]
// 输出：[null,null,null,null,-3,null,0,-2]

struct MinStack {
    stack: Vec<i32>,
    min_stack: Vec<i32>,
}

impl MinStack {
    fn new() -> Self {
        MinStack { stack: Vec::new(), min_stack: Vec::new() }
    }

    fn push(&mut self, val: i32) {
        let cur_min = self.min_stack.last().copied().unwrap_or(i32::MAX);
        self.stack.push(val);
        self.min_stack.push(cur_min.min(val));
    }

    fn pop(&mut self) {
        self.stack.pop();
        self.min_stack.pop();
    }

    fn top(&self) -> i32 {
        *self.stack.last().unwrap()
    }

    fn get_min(&self) -> i32 {
        *self.min_stack.last().unwrap()
    }
}

fn main() {
    let mut ms = MinStack::new();
    ms.push(-2);
    ms.push(0);
    ms.push(-3);
    assert_eq!(ms.get_min(), -3);
    println!("✓ 测试1通过: getMin == -3");

    ms.pop();
    assert_eq!(ms.top(), 0);
    println!("✓ 测试2通过: top == 0");

    assert_eq!(ms.get_min(), -2);
    println!("✓ 测试3通过: getMin == -2");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 辅助栈同步记录当前最小值。
//
// 图示：
//
//     push(-2), push(0), push(-3):
//
//     ┌─────────────────────────────────────────┐
//     │  stack:    [-2, 0, -3]                 │
//     │  min_stack: [-2, -3]                   │
//     │                                          │
//     │  getMin() = -3 (min_stack栈顶)        │
//     │  pop() → 弹出-3                        │
//     │  stack:    [-2, 0]                     │
//     │  min_stack: [-2]                        │
//     │  top() = 0                              │
//     │  getMin() = -2                          │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：所有操作 O(1)
// 空间复杂度：O(n)
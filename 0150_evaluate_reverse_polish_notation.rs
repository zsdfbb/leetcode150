// LeetCode 150. 逆波兰表达式求值 (Evaluate Reverse Polish Notation)
//
// 题目描述：
// 给你一个字符串数组 tokens，表示一个逆波兰表达式。
// 逆波兰表达式：后缀表达式，运算符放在操作数后面。
//
// 示例：
// 输入：tokens = ["2","1","+","3","*"]
// 输出：9
// 解释：((2 + 1) * 3) = 9

struct Solution;

impl Solution {
    pub fn eval_rpn(tokens: Vec<String>) -> i32 {
        let mut stack: Vec<i32> = Vec::new();
        for token in &tokens {
            match token.as_str() {
                "+" => {
                    let b = stack.pop().unwrap();
                    let a = stack.pop().unwrap();
                    stack.push(a + b);
                }
                "-" => {
                    let b = stack.pop().unwrap();
                    let a = stack.pop().unwrap();
                    stack.push(a - b);
                }
                "*" => {
                    let b = stack.pop().unwrap();
                    let a = stack.pop().unwrap();
                    stack.push(a * b);
                }
                "/" => {
                    let b = stack.pop().unwrap();
                    let a = stack.pop().unwrap();
                    stack.push(a / b); /* Rust 整数除法向零截断, 与题意一致 */
                }
                num => stack.push(num.parse::<i32>().unwrap()),
            }
        }
        stack[0]
    }
}

fn main() {
    let v = |arr: &[&str]| arr.iter().map(|s| s.to_string()).collect::<Vec<_>>();

    assert_eq!(Solution::eval_rpn(v(&["2", "1", "+", "3", "*"])), 9);
    println!("✓ 测试1通过: (2+1)*3=9");

    assert_eq!(Solution::eval_rpn(v(&["4", "13", "5", "/", "+"])), 6);
    println!("✓ 测试2通过: 4+(13/5)=6");

    assert_eq!(
        Solution::eval_rpn(v(&["10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"])),
        22
    );
    println!("✓ 测试3通过: 长表达式=22");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 用栈。遇到数字入栈，遇到运算符弹出两个数计算后入栈。
//
// 图示：
//
//     tokens = ["2", "1", "+", "3", "*"]
//
//     ┌─────────────────────────────────────────┐
//     │  "2" → 入栈: [2]                       │
//     │  "1" → 入栈: [2, 1]                    │
//     │  "+" → 弹出 1,2, 计算 2+1=3, 入栈     │
//     │         stack: [3]                       │
//     │  "3" → 入栈: [3, 3]                    │
//     │  "*" → 弹出 3,3, 计算 3*3=9, 入栈     │
//     │         stack: [9]                       │
//     │                                          │
//     │  结果: 9                                 │
//     └─────────────────────────────────────────┘
//
// 注意除法：
// - Python 的 // 是向下取整
// - 题目要求向零取整，用 int(a/b)
// - Rust 的 a/b 本身就是向零截断，与题意一致
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
// LeetCode 22. 括号生成 (Generate Parentheses)
//
// 题目描述：
// 数字 n 代表生成括号的对数，请你设计一个函数，用于能够生成所有可能的并且有效的括号组合。
//
// 示例：
// 输入：n = 3
// 输出：["((()))","(()())","(())()","()(())","()()()"]

struct Solution;

impl Solution {
    pub fn generate_parenthesis(n: i32) -> Vec<String> {
        let mut result = Vec::new();
        let mut path = String::new();
        Self::backtrack(&mut path, 0, 0, n, &mut result);
        result
    }

    fn backtrack(path: &mut String, open: i32, close: i32, n: i32, result: &mut Vec<String>) {
        if path.len() == (2 * n) as usize {
            result.push(path.clone());
            return;
        }

        if open < n {
            path.push('(');
            Self::backtrack(path, open + 1, close, n, result);
            path.pop();
        }
        if close < open {
            path.push(')');
            Self::backtrack(path, open, close + 1, n, result);
            path.pop();
        }
    }
}

fn main() {
    let r = Solution::generate_parenthesis(3);
    assert_eq!(r.len(), 5);
    assert!(r.contains(&"((()))".to_string()));
    println!("✓ 测试1通过: n=3 生成5种");

    assert_eq!(Solution::generate_parenthesis(1), vec!["()".to_string()]);
    println!("✓ 测试2通过: n=1");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 回溯法。维护左右括号数量，只有合法时才添加。
//
// 图示：
//
//     n = 3
//
//     ┌─────────────────────────────────────────┐
//     │  回溯树：                               │
//     │                                          │
//     │                 ()                      │
//     │                /  \                     │
//     │             (())  ()()                  │
//     │            /   \    \                   │
//     │       ((())) (()()) ()()()              │
//     │                                          │
//     │  合法条件：                              │
//     │  - 左括号数 < n 时可以加 '('            │
//     │  - 右括号数 < 左括号数时可以加 ')'      │
//     └─────────────────────────────────────────┘
//
//     以 "(()" 为例：
//     ┌─────────────────────────────────────────┐
//     │  open=2, close=1                        │
//     │  可以加 '(': open < 3                   │
//     │  可以加 ')': close < open               │
//     │                                          │
//     │  加 '(' → "((("                         │
//     │  加 ')' → "(())"                        │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(4^n / √n)（卡特兰数）
// 空间复杂度：O(n)

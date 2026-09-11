// LeetCode 20. 有效的括号 (Valid Parentheses)
//
// 题目描述：
// 给定一个只包含 '(', ')', '{', '}', '[', ']' 的字符串 s，判断字符串是否有效。
// 有效字符串需满足：左括号必须用相同类型的右括号闭合，左括号必须以正确的顺序闭合。
//
// 示例：
// 输入：s = "()[]{}"
// 输出：true

struct Solution;

impl Solution {
    pub fn is_valid(s: String) -> bool {
        let mut stack = Vec::new();

        for c in s.chars() {
            match c {
                '(' | '{' | '[' => stack.push(c),
                ')' => {
                    if stack.pop() != Some('(') {
                        return false;
                    }
                }
                '}' => {
                    if stack.pop() != Some('{') {
                        return false;
                    }
                }
                ']' => {
                    if stack.pop() != Some('[') {
                        return false;
                    }
                }
                _ => {}
            }
        }
        stack.is_empty()
    }
}

fn main() {
    assert_eq!(Solution::is_valid("()".to_string()), true);
    println!("✓ 测试1通过");

    assert_eq!(Solution::is_valid("()[]{}".to_string()), true);
    println!("✓ 测试2通过");

    assert_eq!(Solution::is_valid("(]".to_string()), false);
    println!("✓ 测试3通过");

    assert_eq!(Solution::is_valid("([)]".to_string()), false);
    println!("✓ 测试4通过");

    assert_eq!(Solution::is_valid("{[]}".to_string()), true);
    println!("✓ 测试5通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 栈。遇到左括号入栈，遇到右括号检查栈顶是否匹配。
//
// 图示：
//
//     s = "{[()]}"
//
//     ┌─────────────────────────────────────────┐
//     │  '{' → 入栈: ['{']                    │
//     │  '[' → 入栈: ['{', '[']               │
//     │  '(' → 入栈: ['{', '[', '(']         │
//     │  ')' → 栈顶 '(' 匹配, 出栈           │
//     │          栈: ['{', '[']               │
//     │  ']' → 栈顶 '[' 匹配, 出栈           │
//     │          栈: ['{']                    │
//     │  '}' → 栈顶 '{' 匹配, 出栈           │
//     │          栈: []                        │
//     │                                          │
//     │  栈空 → 有效                           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
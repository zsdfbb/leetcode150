// LeetCode 224. 基本计算器 (Basic Calculator)
//
// 题目描述：
// 给你一个字符串表达式 s，请你实现一个基本计算器来计算并返回它的值。
// 表达式包含 +、-、(、) 和空格。
//
// 示例：
// 输入：s = "(1+(4+5+2)-3)+(6+8)"
// 输出：23

struct Solution;

impl Solution {
    pub fn calculate(s: String) -> i32 {
        let bytes = s.as_bytes();
        // 单栈：每遇到一个 '(' 连续压入 [之前的result, 符号]，共两个 i32
        let mut stack: Vec<i32> = Vec::new();

        let mut result = 0;
        let mut num = 0;
        let mut sign = 1;

        for &ch in bytes {
            if ch >= b'0' && ch <= b'9' {
                num = num * 10 + (ch - b'0') as i32;
            } else if ch == b'+' || ch == b'-' {
                result += sign * num;
                num = 0;
                sign = if ch == b'+' { 1 } else { -1 };
            } else if ch == b'(' {
                stack.push(result);
                stack.push(sign);
                result = 0;
                sign = 1;
            } else if ch == b')' {
                result += sign * num;
                num = 0;
                result *= stack.pop().unwrap(); // 弹出符号
                result += stack.pop().unwrap(); // 弹出之前的结果
            }
        }

        result + sign * num
    }
}

fn main() {
    assert_eq!(Solution::calculate("1 + 1".to_string()), 2);
    println!("✓ 测试1通过: 1 + 1 = 2");

    assert_eq!(Solution::calculate(" 2-1 + 2 ".to_string()), 3);
    println!("✓ 测试2通过: 2-1+2 = 3");

    assert_eq!(Solution::calculate("(1+(4+5+2)-3)+(6+8)".to_string()), 23);
    println!("✓ 测试3通过: (1+(4+5+2)-3)+(6+8) = 23");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 用栈处理括号。遇到 '(' 保存当前结果和符号，遇到 ')' 与栈中结果合并。
//
// 图示：
//
//     s = "(1+(4+5+2)-3)+(6+8)"
//
//     ┌─────────────────────────────────────────┐
//     │  '(' → 保存 result=0, sign=1 到栈      │
//     │  '1' → num=1                           │
//     │  '+' → result=0+1*1=1, num=0           │
//     │  '(' → 保存 result=1, sign=1 到栈      │
//     │  '4' → num=4                           │
//     │  '+' → result=1+1*4=5, num=0           │
//     │  '5' → num=5                           │
//     │  '+' → result=5+1*5=10, num=0          │
//     │  '2' → num=2                           │
//     │  ')' → result=10+1*2=12                │
//     │         result=12*1+1=13               │
//     │  '-' → result=13, sign=-1              │
//     │  '3' → num=3                           │
//     │  ')' → result=13+(-1)*3=10             │
//     │         result=10*1+0=10               │
//     │  '+' → result=10, sign=1               │
//     │  '(' → 保存 result=10, sign=1 到栈     │
//     │  '6' → num=6                           │
//     │  '+' → result=10+1*6=16, num=0         │
//     │  '8' → num=8                           │
//     │  ')' → result=16+1*8=24                │
//     │         result=24*1+10=34？             │
//     │                                          │
//     │  重新计算：                              │
//     │  (1+(4+5+2)-3)+(6+8)                   │
//     │  = (1+11-3)+14                         │
//     │  = 9+14 = 23                            │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
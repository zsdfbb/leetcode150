// LeetCode 9. 回文数 (Palindrome Number)
//
// 题目描述：
// 给你一个整数 x，如果 x 是一个回文整数，返回 true；否则，返回 false。
// 不将整数转为字符串来解决这个问题。
//
// 示例：
// 输入：x = 121
// 输出：true

struct Solution;

impl Solution {
    pub fn is_palindrome(x: i32) -> bool {
        if x < 0 || (x % 10 == 0 && x != 0) {
            return false;
        }

        let mut x = x;
        let mut reversed_half = 0;
        while x > reversed_half {
            reversed_half = reversed_half * 10 + x % 10;
            x /= 10;
        }

        x == reversed_half || x == reversed_half / 10
    }
}

fn main() {
    assert_eq!(Solution::is_palindrome(121), true);
    println!("✓ 测试1通过: 121 是回文");

    assert_eq!(Solution::is_palindrome(-121), false);
    println!("✓ 测试2通过: -121 不是回文");

    assert_eq!(Solution::is_palindrome(10), false);
    println!("✓ 测试3通过: 10 不是回文");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 反转一半的数字进行比较。避免整数溢出。
//
// 图示：
//
//     x = 12321
//
//     ┌─────────────────────────────────────────┐
//     │  初始: x=12321, reversed_half=0        │
//     │                                          │
//     │  第1轮: x=1232, reversed_half=1        │
//     │  第2轮: x=123, reversed_half=12        │
//     │  第3轮: x=12, reversed_half=123        │
//     │                                          │
//     │  x (12) < reversed_half (123), 停止    │
//     │                                          │
//     │  检查: x == reversed_half // 10        │
//     │       12 == 123 // 10 = 12 ✓           │
//     └─────────────────────────────────────────┘
//
//     x = 1221
//
//     ┌─────────────────────────────────────────┐
//     │  第1轮: x=122, reversed_half=1         │
//     │  第2轮: x=12, reversed_half=12         │
//     │                                          │
//     │  x == reversed_half → True             │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(log n)
// 空间复杂度：O(1)
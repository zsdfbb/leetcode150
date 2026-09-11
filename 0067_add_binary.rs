// LeetCode 67. 二进制求和 (Add Binary)
//
// 题目描述：
// 给你两个二进制字符串 a 和 b，以二进制字符串的形式返回它们的和。
//
// 示例：
// 输入：a = "11", b = "1"
// 输出："100"

struct Solution;

impl Solution {
    pub fn add_binary(a: String, b: String) -> String {
        let a = a.as_bytes();
        let b = b.as_bytes();
        let mut result = Vec::new();

        let (mut i, mut j) = (a.len() as isize - 1, b.len() as isize - 1);
        let mut carry = 0;
        while i >= 0 || j >= 0 || carry > 0 {
            let mut sum = carry;
            if i >= 0 {
                sum += (a[i as usize] - b'0') as i32;
                i -= 1;
            }
            if j >= 0 {
                sum += (b[j as usize] - b'0') as i32;
                j -= 1;
            }
            result.push((b'0' + (sum % 2) as u8) as char);
            carry = sum / 2;
        }

        result.iter().rev().collect()
    }
}

fn main() {
    assert_eq!(Solution::add_binary("11".to_string(), "1".to_string()), "100");
    println!("✓ 测试1通过: 11 + 1 = 100");

    assert_eq!(Solution::add_binary("1010".to_string(), "1011".to_string()), "10101");
    println!("✓ 测试2通过: 1010 + 1011 = 10101");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 从末尾开始逐位相加，处理进位。
//
// 图示：
//
//     a = "11", b = "1"
//
//     ┌─────────────────────────────────────────┐
//     │  位置:  1  0                            │
//     │  a:     1  1                            │
//     │  b:        1                            │
//     │                                          │
//     │  位置0: 1+1+0(进位) = 2                 │
//     │         写0，进位1                      │
//     │                                          │
//     │  位置1: 1+0+1(进位) = 2                 │
//     │         写0，进位1                      │
//     │                                          │
//     │  进位1: 写1                             │
//     │                                          │
//     │  结果: "100"                            │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(max(m, n))
// 空间复杂度：O(max(m, n))
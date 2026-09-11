// LeetCode 415. 字符串相加 (Add Strings)
//
// 题目描述：
// 给定两个以字符串形式表示的非负整数 num1 和 num2，返回 num1 和 num2 的和。
// 结果也以字符串形式表示。
//
// 示例：
// 输入：num1 = "11", num2 = "123"
// 输出："134"

struct Solution;

impl Solution {
    pub fn add_strings(num1: String, num2: String) -> String {
        let a = num1.as_bytes();
        let b = num2.as_bytes();
        let mut i = a.len() as i64 - 1;
        let mut j = b.len() as i64 - 1;
        let mut carry = 0i32;
        let mut res = Vec::new();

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
            res.push((b'0' + (sum % 10) as u8) as char);
            carry = sum / 10;
        }

        res.iter().rev().collect()
    }
}

fn main() {
    assert_eq!(Solution::add_strings("11".to_string(), "123".to_string()), "134");
    println!("✓ 测试1通过");

    assert_eq!(Solution::add_strings("456".to_string(), "77".to_string()), "533");
    println!("✓ 测试2通过");

    assert_eq!(Solution::add_strings("0".to_string(), "0".to_string()), "0");
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 从末尾开始逐位相加，类似加法竖式。
//
// 图示：
//
//     num1 = "11", num2 = "123"
//
//     ┌─────────────────────────────────────────┐
//     │      1  1                               │
//     │   + 1  2  3                             │
//     │   ───────                               │
//     │   1  3  4                               │
//     │                                          │
//     │  从右往左：                              │
//     │  1+3=4, 进位0                           │
//     │  1+2=3, 进位0                           │
//     │  0+1=1, 进位0                           │
//     │                                          │
//     │  结果: "134"                            │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(max(m, n))
// 空间复杂度：O(max(m, n))
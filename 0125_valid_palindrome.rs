// LeetCode 125. 验证回文串 (Valid Palindrome)
//
// 题目描述：
// 如果在将所有大写字符转换为小写字符并移除所有非字母数字字符之后，
// 短语正着读和反着读都一样，则可以认为该短语是一个回文串。
//
// 示例：
// 输入：s = "A man, a plan, a canal: Panama"
// 输出：true

struct Solution;

impl Solution {
    pub fn is_palindrome(s: String) -> bool {
        let chars: Vec<char> = s.chars()
            .filter(|c| c.is_alphanumeric())
            .map(|c| c.to_ascii_lowercase())
            .collect();
        let n = chars.len();
        for i in 0..n / 2 {
            if chars[i] != chars[n - 1 - i] {
                return false;
            }
        }
        true
    }
}

fn main() {
    assert_eq!(Solution::is_palindrome("A man, a plan, a canal: Panama".to_string()), true);
    println!("✓ 测试1通过");

    assert_eq!(Solution::is_palindrome("race a car".to_string()), false);
    println!("✓ 测试2通过");

    assert_eq!(Solution::is_palindrome(" ".to_string()), true);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 过滤非字母数字字符，转小写，判断是否回文。
//
// 图示：
//
//     s = "A man, a plan, a canal: Panama"
//
//     ┌─────────────────────────────────────────┐
//     │  过滤后: "amanaplanacanalpanama"       │
//     │  反转后: "amanaplanacanalpanama"       │
//     │  相等 → 是回文                         │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)（过滤后的字符缓冲区）
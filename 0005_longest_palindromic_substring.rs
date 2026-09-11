// LeetCode 5. 最长回文子串 (Longest Palindromic Substring)
//
// 题目描述：
// 给你一个字符串 s，找到 s 中最长的回文子串。
//
// 示例：
// 输入：s = "babad"
// 输出："bab"

struct Solution;

impl Solution {
    pub fn longest_palindrome(s: String) -> String {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let (mut start, mut max_len) = (0usize, 0usize);

        for i in 0..n {
            // 奇数长度回文: 以 i 为中心
            let (mut l, mut r) = (i as isize, i as isize);
            while l >= 0 && (r as usize) < n && bytes[l as usize] == bytes[r as usize] {
                l -= 1;
                r += 1;
            }
            let len = (r - l - 1) as usize;
            if len > max_len {
                max_len = len;
                start = (l + 1) as usize;
            }

            // 偶数长度回文: 以 i 与 i+1 之间为中心
            let (mut l, mut r) = (i as isize, i as isize + 1);
            while l >= 0 && (r as usize) < n && bytes[l as usize] == bytes[r as usize] {
                l -= 1;
                r += 1;
            }
            let len = (r - l - 1) as usize;
            if len > max_len {
                max_len = len;
                start = (l + 1) as usize;
            }
        }

        s[start..start + max_len].to_string()
    }
}

fn main() {
    let r = Solution::longest_palindrome("babad".to_string());
    assert!(r == "bab" || r == "aba", "got {}", r);
    println!("✓ 测试1通过");

    let r = Solution::longest_palindrome("cbbd".to_string());
    assert_eq!(r, "bb");
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 中心扩展法。从每个字符向两边扩展找最长回文。
//
// 图示：
//
//     s = "babad"
//
//     ┌─────────────────────────────────────────┐
//     │  从 i=1 ('a') 扩展:                   │
//     │  左 'b', 右 'b' → 回文 "bab"         │
//     │                                          │
//     │  从 i=2 ('b') 扩展:                   │
//     │  左 'a', 右 'a' → 回文 "aba"         │
//     │                                          │
//     │  最长: "bab" 或 "aba"                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n²)
// 空间复杂度：O(1)
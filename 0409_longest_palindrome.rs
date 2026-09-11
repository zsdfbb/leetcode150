// LeetCode 409. 最长回文串 (Longest Palindrome)
//
// 题目描述：
// 给定一个包含大写字母和小写字母的字符串 s，返回通过这些字母构造成的最长的回文串的长度。
//
// 示例：
// 输入：s = "abccccdd"
// 输出：7

struct Solution;

impl Solution {
    pub fn longest_palindrome(s: String) -> i32 {
        let mut count = [0i32; 128];
        for &b in s.as_bytes() {
            count[b as usize] += 1;
        }
        let mut length = 0;
        let mut has_odd = false;
        for &c in count.iter() {
            length += (c / 2) * 2;              // 偶数次全部使用，奇数次使用 freq-1 次
            if c % 2 == 1 {
                has_odd = true;                 // 标记存在奇数
            }
        }
        length + if has_odd { 1 } else { 0 }    // 有奇数可加 1（放在中间）
    }
}

fn main() {
    assert_eq!(Solution::longest_palindrome("abccccdd".to_string()), 7);
    println!("✓ 测试1通过");

    assert_eq!(Solution::longest_palindrome("a".to_string()), 1);
    println!("✓ 测试2通过");

    assert_eq!(Solution::longest_palindrome("bb".to_string()), 2);
    println!("✓ 测试3通过: 全偶数 \"bb\" -> 2");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 统计每个字符出现次数，偶数次全部使用，奇数次使用 freq-1 次，最后如果有奇数字符可以加1（放在中间）。
//
// 图示：
//
//     s = "abccccdd"
//
//     ┌─────────────────────────────────────────┐
//     │  频率统计:                             │
//     │  a: 1, b: 1, c: 4, d: 2               │
//     │                                          │
//     │  计算:                                  │
//     │  a: 1//2*2 = 0 (奇数，标记有奇数)     │
//     │  b: 1//2*2 = 0 (奇数，标记有奇数)     │
//     │  c: 4//2*2 = 4                         │
//     │  d: 2//2*2 = 2                         │
//     │                                          │
//     │  长度 = 0+0+4+2 = 6                    │
//     │  有奇数字符 → +1 = 7                   │
//     │                                          │
//     │  构造回文: "dccacd" 或 "ccaddc" 等    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
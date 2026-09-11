// LeetCode 3. 无重复字符的最长子串 (Longest Substring Without Repeating Characters)
//
// 题目描述：
// 给定一个字符串 s，请你找出其中不含有重复字符的最长子串的长度。
//
// 示例：
// 输入：s = "abcabcbb"
// 输出：3

struct Solution;

impl Solution {
    pub fn length_of_longest_substring(s: String) -> i32 {
        let bytes = s.as_bytes();
        let mut seen = [false; 128];
        let mut left = 0;
        let mut max_len = 0;

        for right in 0..bytes.len() {
            while seen[bytes[right] as usize] {
                seen[bytes[left] as usize] = false;
                left += 1;
            }
            seen[bytes[right] as usize] = true;
            max_len = max_len.max((right - left + 1) as i32);
        }
        max_len
    }
}

fn main() {
    assert_eq!(Solution::length_of_longest_substring("abcabcbb".to_string()), 3);
    println!("✓ 测试1通过");

    assert_eq!(Solution::length_of_longest_substring("bbbbb".to_string()), 1);
    println!("✓ 测试2通过");

    assert_eq!(Solution::length_of_longest_substring("pwwkew".to_string()), 3);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 滑动窗口+哈希集合。遇到重复字符时收缩左边界。
//
// 图示：
//
//     s = "abcabcbb"
//
//     ┌─────────────────────────────────────────┐
//     │  right=0: 'a', 窗口="a", len=1        │
//     │  right=1: 'b', 窗口="ab", len=2       │
//     │  right=2: 'c', 窗口="abc", len=3      │
//     │  right=3: 'a' 重复! 收缩到 'a' 之后  │
//     │          窗口="bca", len=3             │
//     │  ...                                    │
//     │  最大长度 = 3                           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(min(n, 字符集大小))
// LeetCode 151. 翻转字符串里的单词 (Reverse Words in a String)
//
// 题目描述：
// 给你一个字符串 s ，请你反转字符串中单词的顺序。
// 单词是由非空格字符组成的字符串。s 中至少存在一个单词。
// 反转后的字符串中单词之间用单个空格分隔，且字符串首尾不含空格。
//
// 示例：
// 输入：s = "the sky is blue"
// 输出："blue is sky the"
//
// 输入：s = "  hello world  "
// 输出："world hello"

struct Solution;

impl Solution {
    pub fn reverse_words(s: String) -> String {
        // split_whitespace 按任意连续空白拆分并自动去掉首尾空格
        s.split_whitespace().rev().collect::<Vec<&str>>().join(" ")
    }
}

fn main() {
    assert_eq!(Solution::reverse_words("the sky is blue".to_string()), "blue is sky the");
    println!("✓ 测试1通过: the sky is blue -> blue is sky the");

    assert_eq!(Solution::reverse_words("  hello world  ".to_string()), "world hello");
    println!("✓ 测试2通过: 首尾多余空格被剥除");

    assert_eq!(Solution::reverse_words("a good   example".to_string()), "example good a");
    println!("✓ 测试3通过: 中间多空格自动折叠");

    assert_eq!(Solution::reverse_words("single".to_string()), "single");
    println!("✓ 测试4通过: 单单词边界");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 用 split 把字符串按空白切成单词列表，reverse 反转，' '.join 重新拼接。
// Python 的 str.split() / Rust 的 str.split_whitespace() 都默认按任意连续空白
// 拆分并去掉首尾空格，完美契合本题"单词间只保留一个空格、首尾无空格"的要求。
//
// 图示：
//
//     s = "  the sky   is blue  "
//
//     ┌─────────────────────────────────────────┐
//     │  split  → ['the','sky','is','blue']    │
//     │  rev    → ['blue','is','sky','the']    │
//     │  join   → "blue is sky the"             │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)，n 为字符串长度（中间存储单词数组与结果串）。
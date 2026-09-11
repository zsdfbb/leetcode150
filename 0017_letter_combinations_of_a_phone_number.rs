// LeetCode 17. 电话号码的字母组合 (Letter Combinations of a Phone Number)
//
// 题目描述：
// 给定一个仅包含数字 2-9 的字符串，返回所有它能表示的字母组合。
//
// 示例：
// 输入：digits = "23"
// 输出：["ad","ae","af","bd","be","bf","cd","ce","cf"]

struct Solution;

impl Solution {
    pub fn letter_combinations(digits: String) -> Vec<String> {
        if digits.is_empty() {
            return Vec::new();
        }

        let mapping: [&str; 10] = ["", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"];

        let mut result = vec![String::new()];
        for ch in digits.chars() {
            let letters = mapping[ch as usize - '0' as usize];
            let mut next = Vec::new();
            for prefix in &result {
                for c in letters.chars() {
                    let mut s = prefix.clone();
                    s.push(c);
                    next.push(s);
                }
            }
            result = next;
        }
        result
    }
}

fn main() {
    let mut r = Solution::letter_combinations("23".to_string());
    r.sort();
    let expected = vec!["ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"]
        .iter()
        .map(|s| s.to_string())
        .collect::<Vec<_>>();
    assert_eq!(r, expected);
    println!("✓ 测试1通过");

    let r = Solution::letter_combinations(String::new());
    assert_eq!(r, Vec::<String>::new());
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 回溯法，对每个数字对应的字母进行组合。
// 每步递归选择当前数字的一个字母，拼接到路径上，走到末尾时收集一条完整组合。
// 这里采用等价的自底向上迭代实现：逐步把每个数字对应的字母展开到结果集合中。
//
// 时间复杂度：O(4^n * n)，n 为数字个数（每个数字最多对应 4 个字母）。
// 空间复杂度：O(4^n)（结果存储，递归/迭代过程中的临时集合）。
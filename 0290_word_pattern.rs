// LeetCode 290. 单词规律 (Word Pattern)
//
// 题目描述：
// 给定一种规律 pattern 和一个字符串 s，判断 s 是否遵循相同的规律。
// 这里的规律指完全匹配，即 pattern 中的每个字母对应 s 中的一个单词。
//
// 示例：
// 输入：pattern = "abba", s = "dog cat cat dog"
// 输出：true

use std::collections::HashMap;

struct Solution;

impl Solution {
    pub fn word_pattern(pattern: String, s: String) -> bool {
        let words: Vec<&str> = s.split_whitespace().collect();
        if pattern.len() != words.len() {
            return false;
        }

        let mut char_to_word: HashMap<char, &str> = HashMap::new();
        let mut word_to_char: HashMap<&str, char> = HashMap::new();

        for (c, w) in pattern.chars().zip(words.iter()) {
            if let Some(&saved) = char_to_word.get(&c) {
                if saved != *w {
                    return false;
                }
            } else {
                char_to_word.insert(c, w);
            }

            if let Some(&saved) = word_to_char.get(w) {
                if saved != c {
                    return false;
                }
            } else {
                word_to_char.insert(w, c);
            }
        }

        true
    }
}

fn main() {
    assert_eq!(Solution::word_pattern("abba".to_string(), "dog cat cat dog".to_string()), true);
    println!("✓ 测试1通过: \"abba\" 匹配 \"dog cat cat dog\"");

    assert_eq!(Solution::word_pattern("abba".to_string(), "dog cat cat fish".to_string()), false);
    println!("✓ 测试2通过: 不匹配");

    assert_eq!(Solution::word_pattern("aaaa".to_string(), "dog cat cat dog".to_string()), false);
    println!("✓ 测试3通过: 长度相同但不匹配");

    assert_eq!(Solution::word_pattern("abba".to_string(), "dog".to_string()), false);
    println!("✓ 测试4通过: 长度不同");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 与同构字符串类似，建立字母和单词之间的双向映射。
//
// 图示：
//
//     pattern = "abba", s = "dog cat cat dog"
//
//     ┌─────────────────────────────┐
//     │  a → dog                    │
//     │  b → cat                    │
//     │  b → cat (一致)             │
//     │  a → dog (一致)             │
//     │                             │
//     │  双向映射一致 ✓             │
//     └─────────────────────────────┘
//
//     pattern = "abba", s = "dog cat cat fish"
//
//     ┌─────────────────────────────┐
//     │  a → dog                    │
//     │  b → cat                    │
//     │  b → cat (一致)             │
//     │  a → fish (冲突！a之前是dog)│
//     └─────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(k)，k = pattern 中不同字符数
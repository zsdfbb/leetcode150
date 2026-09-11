// LeetCode 30. 串联所有单词的子串 (Substring with Concatenation of All Words)
//
// 题目描述：
// 给定一个字符串 s 和一个字符串数组 words。words 中所有字符串长度相同。
// s 中的串联子串是指一个包含 words 中所有字符串以任意顺序排列连接起来的子串。
// 返回所有串联子串的起始索引。
//
// 示例：
// 输入：s = "barfoothefoobarman", words = ["foo","bar"]
// 输出：[0,9]

use std::collections::HashMap;

struct Solution;

impl Solution {
    pub fn find_substring(s: String, words: Vec<String>) -> Vec<i32> {
        let mut result = Vec::new();
        if s.is_empty() || words.is_empty() {
            return result;
        }

        let wl = words[0].len();
        let num_words = words.len();
        let slen = s.len();

        let mut need: HashMap<&str, i32> = HashMap::new();
        for w in &words {
            *need.entry(w.as_str()).or_insert(0) += 1;
        }

        for i in 0..wl {
            let mut have: HashMap<&str, i32> = HashMap::new();
            let mut left = i;
            let mut count = 0;
            let mut j = i;

            while j + wl <= slen {
                let word = &s[j..j + wl];

                if let Some(&needc) = need.get(word) {
                    *have.entry(word).or_insert(0) += 1;
                    count += 1;

                    while *have.get(word).unwrap() > needc {
                        let left_word = &s[left..left + wl];
                        *have.get_mut(left_word).unwrap() -= 1;
                        count -= 1;
                        left += wl;
                    }

                    if count == num_words {
                        result.push(left as i32);
                    }
                } else {
                    have.clear();
                    count = 0;
                    left = j + wl;
                }

                j += wl;
            }
        }

        result
    }
}

fn main() {
    let v = |arr: &[&str]| arr.iter().map(|s| s.to_string()).collect::<Vec<_>>();

    let mut r = Solution::find_substring("barfoothefoobarman".to_string(), v(&["foo", "bar"]));
    r.sort();
    assert_eq!(r, vec![0, 9]);
    println!("✓ 测试1通过: \"barfoothefoobarman\", [\"foo\",\"bar\"] -> [0,9]");

    let mut r = Solution::find_substring(
        "wordgoodgoodgoodbestword".to_string(),
        v(&["word", "good", "best", "word"]),
    );
    r.sort();
    assert_eq!(r, Vec::<i32>::new());
    println!("✓ 测试2通过: 无匹配 -> []");

    let mut r = Solution::find_substring(
        "barfoofoobarthefoobarman".to_string(),
        v(&["bar", "foo", "the"]),
    );
    r.sort();
    assert_eq!(r, vec![6, 9, 12]);
    println!("✓ 测试3通过: [6,9,12]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 固定窗口大小的滑动窗口。窗口大小 = words 总长度。
// 对每个起始位置检查窗口内的单词是否匹配。
//
// 图示：
//
//     s = "barfoothefoobarman", words = ["foo", "bar"]
//     word_len = 3, num_words = 2, total_len = 6
//
//     从位置0开始：
//     ┌─────────────────────────────────────┐
//     │  b a r f o o t h e f o o b a r m a n│
//     │  [-----]                            │
//     │  "bar" 在 words 中                  │
//     │                                      │
//     │  [-----]                            │
//     │  "foo" 在 words 中                  │
//     │  count = 2 = num_words              │
//     │  添加索引 0                          │
//     └─────────────────────────────────────┘
//
//     从位置9开始：
//     ┌─────────────────────────────────────┐
//     │  b a r f o o t h e f o o b a r m a n│
//     │           [-----]                   │
//     │  "foo" 在 words 中                  │
//     │                                      │
//     │           [-----]                   │
//     │  "bar" 在 words 中                  │
//     │  count = 2 = num_words              │
//     │  添加索引 9                          │
//     └─────────────────────────────────────┘
//
//     优化：
//     - 由于 word_len 相同，只需尝试 word_len 个起始位置
//     - 每个起始位置用滑动窗口检查
//
// 时间复杂度：O(n * word_len)
// 空间复杂度：O(k)，k = words 中不同单词数

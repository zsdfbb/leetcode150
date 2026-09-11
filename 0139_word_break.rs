// LeetCode 139. 单词拆分 (Word Break)
//
// 题目描述：
// 给你一个字符串 s 和一个字符串列表 wordDict 作为字典。
// 如果可以利用字典中出现的一个或多个单词拼接出 s 则返回 true。
//
// 示例：
// 输入：s = "leetcode", wordDict = ["leet","code"]
// 输出：true

use std::collections::HashSet;

struct Solution;

impl Solution {
    pub fn word_break(s: String, word_dict: Vec<String>) -> bool {
        let word_set: HashSet<String> = word_dict.iter().cloned().collect();
        let n = s.len();
        // dp[i] 表示 s[0:i] 是否可以被拆分
        let mut dp = vec![false; n + 1];
        dp[0] = true;

        for i in 1..=n {
            for j in 0..i {
                if dp[j] && word_set.contains(&s[j..i]) {
                    dp[i] = true;
                    break;
                }
            }
        }

        dp[n]
    }
}

fn main() {
    let v = |arr: &[&str]| arr.iter().map(|x| x.to_string()).collect::<Vec<_>>();

    assert_eq!(Solution::word_break("leetcode".to_string(), v(&["leet", "code"])), true);
    println!("✓ 测试1通过");

    assert_eq!(Solution::word_break("applepenapple".to_string(), v(&["apple", "pen"])), true);
    println!("✓ 测试2通过");

    assert_eq!(Solution::word_break("catsandog".to_string(), v(&["cats", "dog", "sand", "and", "cat"])), false);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 动态规划。dp[i] 表示 s[0:i] 是否可以被拆分。
//
// 图示：
//
//     s = "leetcode", wordDict = ["leet", "code"]
//
//     ┌─────────────────────────────────────────┐
//     │  dp[0] = True (空字符串)               │
//     │                                          │
//     │  dp[4] = True (s[0:4]="leet" 在字典)  │
//     │  dp[8] = True (dp[4]=True 且           │
//     │          s[4:8]="code" 在字典)         │
//     │                                          │
//     │  结果: dp[8] = True                     │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n² × m)，n是s长度，m是平均单词长度
// 空间复杂度：O(n)
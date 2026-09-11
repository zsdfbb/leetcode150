// LeetCode 49. 字母异位词分组 (Group Anagrams)
//
// 题目描述：
// 给你一个字符串数组，请你将字母异位词组合在一起。可以按任意顺序返回结果。
// 字母异位词是由重新排列源单词的所有字母得到的一个新单词。
//
// 示例：
// 输入：strs = ["eat","tea","tan","ate","nat","bat"]
// 输出：[["bat"],["nat","tan"],["ate","eat","tea"]]

use std::collections::HashMap;

struct Solution;

impl Solution {
    pub fn group_anagrams(strs: Vec<String>) -> Vec<Vec<String>> {
        let mut map: HashMap<String, Vec<String>> = HashMap::new();

        for s in strs {
            let mut key: Vec<char> = s.chars().collect();
            key.sort_unstable();
            let key: String = key.into_iter().collect();
            map.entry(key).or_insert_with(Vec::new).push(s);
        }

        map.into_values().collect()
    }
}

fn main() {
    let v = |arr: &[&str]| arr.iter().map(|s| s.to_string()).collect::<Vec<_>>();

    // 测试1
    let mut result = Solution::group_anagrams(v(&["eat", "tea", "tan", "ate", "nat", "bat"]));
    for g in result.iter_mut() {
        g.sort();
    }
    result.sort();
    // 每组排序、组间排序后与期望一致
    let exp: Vec<Vec<String>> = vec![
        vec!["ate", "eat", "tea"],
        vec!["bat"],
        vec!["nat", "tan"],
    ]
    .into_iter()
    .map(|g| g.into_iter().map(|s| s.to_string()).collect())
    .collect();
    assert_eq!(result, exp);
    println!("✓ 测试1通过");

    // 测试2
    assert_eq!(Solution::group_anagrams(v(&[""])), vec![vec!["".to_string()]]);
    println!("✓ 测试2通过");

    // 测试3
    assert_eq!(Solution::group_anagrams(v(&["a"])), vec![vec!["a".to_string()]]);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 将排序后的字符串作为 key，异位词会有相同的 key。
//
// 图示：
//
//     strs = ["eat", "tea", "tan", "ate", "nat", "bat"]
//
//     ┌─────────────────────────────────────────┐
//     │  字符串    排序后    分组                │
//     │  "eat"  → "aet"  → group["aet"]        │
//     │  "tea"  → "aet"  → group["aet"]        │
//     │  "tan"  → "ant"  → group["ant"]        │
//     │  "ate"  → "aet"  → group["aet"]        │
//     │  "nat"  → "ant"  → group["ant"]        │
//     │  "bat"  → "abt"  → group["abt"]        │
//     └─────────────────────────────────────────┘
//
//     结果：
//     group["aet"] = ["eat", "tea", "ate"]
//     group["ant"] = ["tan", "nat"]
//     group["abt"] = ["bat"]
//
//     返回: [["eat","tea","ate"], ["tan","nat"], ["bat"]]
//
// 为什么有效？
// - 异位词的定义：包含相同字符，只是顺序不同
// - 排序后，异位词会变成相同的字符串
// - 用排序结果作为 key，可以将异位词分组
//
// 时间复杂度：O(n × k × log k)，n 是字符串数量，k 是最大字符串长度
// 空间复杂度：O(n × k)
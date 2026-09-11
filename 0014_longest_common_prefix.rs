// LeetCode 14. 最长公共前缀 (Longest Common Prefix)
//
// 题目描述：
// 编写一个函数来查找字符串数组中的最长公共前缀。
// 如果不存在公共前缀，返回空字符串 ""。
//
// 示例：
// 输入：strs = ["flower","flow","flight"]
// 输出："fl"
//
// 输入：strs = ["dog","racecar","car"]
// 输出：""
// 解释：输入不存在公共前缀。

struct Solution;

impl Solution {
    pub fn longest_common_prefix(strs: Vec<String>) -> String {
        if strs.is_empty() {
            return String::new();
        }
        let first = strs[0].as_bytes();
        for i in 0..first.len() {
            let c = first[i];
            for s in &strs[1..] {
                let b = s.as_bytes();
                if i >= b.len() || b[i] != c {
                    return strs[0][..i].to_string();
                }
            }
        }
        strs[0].clone()
    }
}

fn main() {
    let v = |arr: &[&str]| arr.iter().map(|s| s.to_string()).collect::<Vec<_>>();

    assert_eq!(Solution::longest_common_prefix(v(&["flower", "flow", "flight"])), "fl");
    println!("✓ 测试1通过");

    assert_eq!(Solution::longest_common_prefix(v(&["dog", "racecar", "car"])), "");
    println!("✓ 测试2通过");

    assert_eq!(Solution::longest_common_prefix(v(&["interspace", "interstellar", "interstate"])), "inters");
    println!("✓ 测试3通过");

    assert_eq!(Solution::longest_common_prefix(Vec::new()), "");
    println!("✓ 测试4通过: 空数组边界");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 纵向扫描。依次比较所有字符串的第 i 个字符，一旦出现不一致，立即返回前缀。
//
// 图示：
//
//     strs = ["flower", "flow", "flight"]
//
//     ┌─────────────────────────────────────────┐
//     │  位置 i:   0   1   2   3   4   5      │
//     │  flower:   f   l   o   w   e   r      │
//     │  flow  :   f   l   o   w              │
//     │  flight:   f   l   i   g   h   t      │
//     │                                         │
//     │  i=0: f==f==f → 继续                  │
//     │  i=1: l==l==l → 继续                  │
//     │  i=2: o==o vs i ✗ → 返回 "fl"        │
//     └─────────────────────────────────────────┘
//
//     比较顺序：把第一个字符串作为基准，逐列向下比对所有其他字符串。
//
// 时间复杂度：O(S)，S 是所有字符串的字符总数（最坏情况每个字符都比到末尾）。
// 空间复杂度：O(1)（除了返回值外不使用额外空间）。
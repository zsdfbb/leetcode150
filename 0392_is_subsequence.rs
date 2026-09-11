// LeetCode 392. 判断子序列 (Is Subsequence)
//
// 题目描述：
// 给定字符串 s 和 t ，判断 s 是否为 t 的子序列。
// 字符串的一个子序列是原始字符串删除一些（也可以不删除）字符而不改变剩余字符相对位置形成的新字符串。
// （例如，"ace" 是 "abcde" 的一个子序列，而 "aec" 不是）。
//
// 示例：
// 输入：s = "abc", t = "ahbgdc"
// 输出：true
//
// 输入：s = "axc", t = "ahbgdc"
// 输出：false

struct Solution;

impl Solution {
    pub fn is_subsequence(s: String, t: String) -> bool {
        let sb = s.as_bytes();
        let tb = t.as_bytes();
        let mut i = 0;
        let mut j = 0;
        while i < sb.len() && j < tb.len() {
            if sb[i] == tb[j] {
                i += 1;
            }
            j += 1;
        }
        i == sb.len()
    }
}

fn main() {
    assert!(Solution::is_subsequence("abc".to_string(), "ahbgdc".to_string()));
    println!("✓ 测试1通过: 'abc' 是 'ahbgdc' 的子序列");

    assert!(!Solution::is_subsequence("axc".to_string(), "ahbgdc".to_string()));
    println!("✓ 测试2通过: 'axc' 不是 'ahbgdc' 的子序列");

    assert!(Solution::is_subsequence("".to_string(), "ahbgdc".to_string()));
    println!("✓ 测试3通过: 空串是任意串的子序列");

    assert!(Solution::is_subsequence("abc".to_string(), "abc".to_string()));
    println!("✓ 测试4通过: 'abc' 是 'abc' 的子序列");

    assert!(!Solution::is_subsequence("abcd".to_string(), "abc".to_string()));
    println!("✓ 测试5通过: 长度更长时不是子序列");

    assert!(!Solution::is_subsequence("abc".to_string(), "abd".to_string()));
    println!("✓ 测试6通过: 同长度不同则不是子序列");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针。i 指向 s 当前要匹配的字符，j 沿 t 扫描。当 s[i] == t[j] 时说明
// 匹配上一个字符，i 前进一步；无论如何 j 都要前进。最终若 i 走完整个 s，
// 则 s 是 t 的子序列。
//
// 图示：
//
//     s = "abc", t = "ahbgdc"
//
//     ┌─────────────────────────────────────────┐
//     │  s:   a  b  c                           │
//     │        ↑                                │
//     │        i                                │
//     │                                          │
//     │  t:   a  h  b  g  d  c                  │
//     │        ↑                                │
//     │        j                                │
//     │                                          │
//     │  j=0: s[0]='a' == t[0]='a' → i=1, j=1 │
//     │  j=1: s[1]='b' != t[1]='h' → j=2      │
//     │  j=2: s[1]='b' == t[2]='b' → i=2, j=3 │
//     │  j=3: s[2]='c' != t[3]='g' → j=4      │
//     │  j=4: s[2]='c' != t[4]='d' → j=5      │
//     │  j=5: s[2]='c' == t[5]='c' → i=3, j=6 │
//     │                                          │
//     │  i == len(s) == 3，返回 True           │
//     └─────────────────────────────────────────┘
//
//     反例 s = "axc", t = "ahbgdc"：
//
//     ┌─────────────────────────────────────────┐
//     │  s:   a  x  c                           │
//     │        ↑                                │
//     │        i                                │
//     │                                          │
//     │  t:   a  h  b  g  d  c                  │
//     │        ↑                                │
//     │        j                                │
//     │                                          │
//     │  j=0: 'a' == 'a' → i=1, j=1           │
//     │  j=1: 'x' != 'h' → j=2                │
//     │  j=2: 'x' != 'b' → j=3                │
//     │  j=3: 'x' != 'g' → j=4                │
//     │  j=4: 'x' != 'd' → j=5                │
//     │  j=5: 'x' != 'c' → j=6                │
//     │                                          │
//     │  i = 1 < 3，循环结束，返回 False       │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(|t|) — j 最多遍历 t 一次
// 空间复杂度：O(1) — 仅用两个指针
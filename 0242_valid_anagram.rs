// LeetCode 242. 有效的字母异位词 (Valid Anagram)
//
// 题目描述：
// 给定两个字符串 s 和 t ，编写一个函数来判断 t 是否是 s 的字母异位词。
//
// 示例：
// 输入：s = "anagram", t = "nagaram"
// 输出：true

struct Solution;

impl Solution {
    pub fn is_anagram(s: String, t: String) -> bool {
        let mut cnt = vec![0; 26];

        for b in s.bytes() {
            cnt[(b - b'a') as usize] += 1;
        }
        for b in t.bytes() {
            cnt[(b - b'a') as usize] -= 1;
        }

        cnt.into_iter().all(|c| c == 0)
    }
}

fn main() {
    assert_eq!(Solution::is_anagram("anagram".to_string(), "nagaram".to_string()), true);
    println!("✓ 测试1通过: \"anagram\" 和 \"nagaram\" 是异位词");

    assert_eq!(Solution::is_anagram("rat".to_string(), "car".to_string()), false);
    println!("✓ 测试2通过: \"rat\" 和 \"car\" 不是异位词");

    assert_eq!(Solution::is_anagram("a".to_string(), "ab".to_string()), false);
    println!("✓ 测试3通过: 长度不同");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 统计每个字符出现的次数。异位词的字符频率必须完全相同。
//
// 图示：
//
//     s = "anagram", t = "nagaram"
//
//     统计 s 的字符频率：
//     ┌─────────────────────────────┐
//     │  a: 3                       │
//     │  n: 1                       │
//     │  g: 1                       │
//     │  r: 1                       │
//     │  m: 1                       │
//     └─────────────────────────────┘
//
//     遍历 t，逐个减少计数：
//     ┌─────────────────────────────┐
//     │  n: 1-1=0 ✓                 │
//     │  a: 3-1=2 ✓                 │
//     │  g: 1-1=0 ✓                 │
//     │  a: 2-1=1 ✓                 │
//     │  r: 1-1=0 ✓                 │
//     │  a: 1-1=0 ✓                 │
//     │  m: 1-1=0 ✓                 │
//     │                             │
//     │  所有计数归零 → 是异位词    │
//     └─────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)（最多26个字母）
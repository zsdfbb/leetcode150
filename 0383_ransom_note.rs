// LeetCode 383. 赎金信 (Ransom Note)
//
// 题目描述：
// 给你两个字符串 ransomNote 和 magazine，判断 ransomNote 能不能由 magazine 里面的字符构成。
// magazine 中的每个字符只能在 ransomNote 中使用一次。
//
// 示例：
// 输入：ransomNote = "a", magazine = "b"
// 输出：false

struct Solution;

impl Solution {
    pub fn can_construct(ransom_note: String, magazine: String) -> bool {
        let mut count = vec![0i32; 26];
        for &b in magazine.as_bytes() {
            count[(b - b'a') as usize] += 1;
        }
        for &b in ransom_note.as_bytes() {
            let idx = (b - b'a') as usize;
            if count[idx] <= 0 {
                return false;
            }
            count[idx] -= 1;
        }
        true
    }
}

fn main() {
    assert!(!Solution::can_construct("a".to_string(), "b".to_string()));
    println!("✓ 测试1通过");

    assert!(!Solution::can_construct("aa".to_string(), "ab".to_string()));
    println!("✓ 测试2通过");

    assert!(Solution::can_construct("aa".to_string(), "aab".to_string()));
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 统计 magazine 字符频率，检查 ransomNote 字符是否足够。
//
// 图示：
//
//     ransomNote = "aa", magazine = "aab"
//
//     ┌─────────────────────────────────────────┐
//     │  magazine 频率: {a:2, b:1}             │
//     │                                          │
//     │  消耗 'a': {a:1, b:1}                 │
//     │  消耗 'a': {a:0, b:1}                 │
//     │                                          │
//     │  所有字符足够 → true                   │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n + m)
// 空间复杂度：O(1)
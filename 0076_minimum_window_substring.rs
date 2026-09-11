// LeetCode 76. 最小覆盖子串 (Minimum Window Substring)
//
// 题目描述：
// 给你一个字符串 s、一个字符串 t。返回 s 中涵盖 t 所有字符的最小子串。
//
// 示例：
// 输入：s = "ADOBECODEBANC", t = "ABC"
// 输出："BANC"

struct Solution;

impl Solution {
    pub fn min_window(s: String, t: String) -> String {
        let s = s.into_bytes();
        let t = t.into_bytes();

        // 需求表: need[c] > 0 表示 t 需要该字符及数量
        let mut need = [0i32; 128];
        let mut need_count = 0;
        for &b in &t {
            if need[b as usize] == 0 {
                need_count += 1;
            }
            need[b as usize] += 1;
        }

        let mut window = [0i32; 128];
        let mut formed = 0;
        let mut min_len = usize::MAX;
        let mut min_left = 0;
        let mut left = 0;

        for (right, &c) in s.iter().enumerate() {
            window[c as usize] += 1;
            if need[c as usize] > 0 && window[c as usize] == need[c as usize] {
                formed += 1;
            }

            while formed == need_count {
                let len = right - left + 1;
                if len < min_len {
                    min_len = len;
                    min_left = left;
                }
                let lc = s[left] as usize;
                window[lc] -= 1;
                if need[lc] > 0 && window[lc] < need[lc] {
                    formed -= 1;
                }
                left += 1;
            }
        }

        if min_len == usize::MAX {
            return String::new();
        }
        String::from_utf8(s[min_left..min_left + min_len].to_vec()).unwrap()
    }
}

fn main() {
    assert_eq!(
        Solution::min_window("ADOBECODEBANC".to_string(), "ABC".to_string()),
        "BANC"
    );
    println!("✓ 测试1通过");

    assert_eq!(Solution::min_window("a".to_string(), "a".to_string()), "a");
    println!("✓ 测试2通过");

    assert_eq!(Solution::min_window("a".to_string(), "aa".to_string()), "");
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 滑动窗口。扩展右边界直到包含t所有字符，然后收缩左边界优化。
//
// 图示：
//
//     s = "ADOBECODEBANC", t = "ABC"
//
//     ┌─────────────────────────────────────────┐
//     │  扩展右边界找到 "ADOBEC" (包含ABC)    │
//     │  收缩左边界 → "DOBEC" (缺A)           │
//     │  继续扩展 → "CODEBA" (包含ABC)        │
//     │  收缩 → "ODEBANC" (仍包含ABC)         │
//     │  收缩 → "BANC" (包含ABC，长度4)       │
//     │                                          │
//     │  最小窗口: "BANC"                      │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(k)，k是字符集大小
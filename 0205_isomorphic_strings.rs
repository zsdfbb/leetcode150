// LeetCode 205. 同构字符串 (Isomorphic Strings)
//
// 题目描述：
// 给定两个字符串 s 和 t，判断它们是否是同构的。
// 如果 s 中的字符可以被替换得到 t，则两个字符串是同构的。
//
// 示例：
// 输入：s = "egg", t = "add"
// 输出：true

struct Solution;

impl Solution {
    pub fn is_isomorphic(s: String, t: String) -> bool {
        let s = s.as_bytes();
        let t = t.as_bytes();
        if s.len() != t.len() {
            return false;
        }

        let mut s_to_t: [i32; 256] = [-1; 256];
        let mut t_to_s: [i32; 256] = [-1; 256];

        for i in 0..s.len() {
            let c1 = s[i] as usize;
            let c2 = t[i] as usize;

            if s_to_t[c1] == -1 {
                s_to_t[c1] = c2 as i32;
            } else if s_to_t[c1] != c2 as i32 {
                return false;
            }

            if t_to_s[c2] == -1 {
                t_to_s[c2] = c1 as i32;
            } else if t_to_s[c2] != c1 as i32 {
                return false;
            }
        }
        true
    }
}

fn main() {
    // 测试1
    assert!(Solution::is_isomorphic("egg".to_string(), "add".to_string()));
    println!("✓ 测试1通过: \"egg\" 和 \"add\" 同构");

    // 测试2
    assert!(!Solution::is_isomorphic("foo".to_string(), "bar".to_string()));
    println!("✓ 测试2通过: \"foo\" 和 \"bar\" 不同构");

    // 测试3
    assert!(Solution::is_isomorphic("paper".to_string(), "title".to_string()));
    println!("✓ 测试3通过: \"paper\" 和 \"title\" 同构");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双向映射。s→t 和 t→s 的映射必须一致。
//
// 图示：
//
//     s = "egg", t = "add"
//
//     ┌─────────────────────────────┐
//     │  s: e → g → g              │
//     │  t: a → d → d              │
//     │                             │
//     │  s_to_t: e→a, g→d          │
//     │  t_to_s: a→e, d→g          │
//     │                             │
//     │  映射一致 ✓                 │
//     └─────────────────────────────┘
//
//     s = "foo", t = "bar"
//
//     ┌─────────────────────────────┐
//     │  s: f → o → o              │
//     │  t: b → a → r              │
//     │                             │
//     │  s_to_t: f→b, o→a          │
//     │  然后 o→r，但之前 o→a      │
//     │  冲突！ ✗                   │
//     └─────────────────────────────┘
//
// 为什么需要双向映射？
// - 只检查 s→t：会把 "ab" 和 "aa" 判为同构（都是 a→a）
// - 必须确保 t→s 也是一对一映射
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
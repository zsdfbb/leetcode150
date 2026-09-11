// LeetCode 394. 字符串解码 (Decode String)
//
// 题目描述：
// 给定一个经过编码的字符串，返回它解码后的字符串。
// 编码规则：k[encoded_string]，表示其中的 encoded_string 正好重复 k 次。
//
// 示例：
// 输入：s = "3[a2[c]]"
// 输出："accaccacc"

struct Solution;

impl Solution {
    pub fn decode_string(s: String) -> String {
        let mut num = 0usize;
        let mut cur = String::new();
        let mut stack: Vec<(String, usize)> = Vec::new();

        for c in s.chars() {
            if c.is_ascii_digit() {
                num = num * 10 + (c as u8 - b'0') as usize;
            } else if c == '[' {
                stack.push((cur.clone(), num));   // 保存前缀与重复次数
                cur.clear();
                num = 0;
            } else if c == ']' {
                let (prev, n) = stack.pop().unwrap();
                cur = format!("{}{}", prev, cur.repeat(n));
            } else {
                cur.push(c);
            }
        }
        cur
    }
}

fn main() {
    assert_eq!(Solution::decode_string("3[a2[c]]".to_string()), "accaccacc");
    println!("✓ 测试1通过");

    assert_eq!(Solution::decode_string("2[abc]3[cd]ef".to_string()), "abcabccdcdcdef");
    println!("✓ 测试2通过");

    let r = Solution::decode_string("100[leetcode]".to_string());
    assert_eq!(r.len(), 800);
    assert!(r.starts_with("leetcodeleetcode"));
    println!("✓ 测试3通过: 多位数 100 次重复");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 用栈保存嵌套的字符串和数字。
//
// 图示：
//
//     s = "3[a2[c]]"
//
//     ┌─────────────────────────────────────────┐
//     │  遇到 '3': num=3                       │
//     │  遇到 '[': push ("", 3), 清空         │
//     │  遇到 'a': current_str="a"            │
//     │  遇到 '2': num=2                       │
//     │  遇到 '[': push ("a", 2), 清空        │
//     │  遇到 'c': current_str="c"            │
//     │  遇到 ']': pop ("a", 2)               │
//     │          current_str = "a" + "c"*2 = "acc"│
//     │  遇到 ']': pop ("", 3)                │
//     │          current_str = "" + "acc"*3    │
//     │          = "accaccacc"                 │
//     │                                          │
//     │  结果: "accaccacc"                     │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n × maxK^d)，d是嵌套深度
// 空间复杂度：O(n)
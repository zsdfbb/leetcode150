// LeetCode 344. 反转字符串 (Reverse String)
//
// 题目描述：
// 编写一个函数，其作用是将输入的字符串反转过来。
//
// 示例：
// 输入：s = ["h","e","l","l","o"]
// 输出：["o","l","l","e","h"]

struct Solution;

impl Solution {
    pub fn reverse_string(s: &mut Vec<char>) {
        let mut left = 0;
        let mut right = s.len() - 1;
        while left < right {
            s.swap(left, right);
            left += 1;
            right -= 1;
        }
    }
}

fn main() {
    let mut s1 = vec!['h', 'e', 'l', 'l', 'o'];
    Solution::reverse_string(&mut s1);
    assert_eq!(s1, vec!['o', 'l', 'l', 'e', 'h']);
    println!("✓ 测试1通过");

    let mut s2 = vec!['H', 'a', 'n', 'n', 'a', 'h'];
    Solution::reverse_string(&mut s2);
    assert_eq!(s2, vec!['h', 'a', 'n', 'n', 'a', 'H']);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针，左右交换。
//
// 图示：
//
//     s = ["h", "e", "l", "l", "o"]
//
//     ┌─────────────────────────────────────────┐
//     │  初始: [h, e, l, l, o]                │
//     │          ↑           ↑                  │
//     │          L           R                  │
//     │                                          │
//     │  交换h,o: [o, e, l, l, h]             │
//     │           ↑     ↑                       │
//     │           L     R                       │
//     │                                          │
//     │  交换e,l: [o, l, l, e, h]             │
//     │               ↑                         │
//     │               L=R                       │
//     │                                          │
//     │  结果: ["o","l","l","e","h"]           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
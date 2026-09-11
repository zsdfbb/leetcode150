// LeetCode 201. 数字范围按位与 (Bitwise AND of Numbers Range)
//
// 题目描述：
// 给你两个整数 left 和 right，表示区间 [left, right]，返回区间内所有数字的按位与。
//
// 示例：
// 输入：left = 5, right = 7
// 输出：4

struct Solution;

impl Solution {
    pub fn range_bitwise_and(mut left: i32, mut right: i32) -> i32 {
        let mut shift = 0;
        while left < right {
            left >>= 1;
            right >>= 1;
            shift += 1;
        }
        left << shift
    }
}

fn main() {
    assert_eq!(Solution::range_bitwise_and(5, 7), 4);
    println!("✓ 测试1通过: [5,7] -> 4");

    assert_eq!(Solution::range_bitwise_and(0, 1), 0);
    println!("✓ 测试2通过: [0,1] -> 0");

    assert_eq!(Solution::range_bitwise_and(1, 1), 1);
    println!("✓ 测试3通过: [1,1] -> 1");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 找到两个数的公共前缀，后面补0。
//
// 图示：
//
//     left = 5 (101), right = 7 (111)
//
//     ┌─────────────────────────────────────────┐
//     │  二进制：                               │
//     │  5 = 101                                │
//     │  6 = 110                                │
//     │  7 = 111                                │
//     │                                          │
//     │  公共前缀是 "1"                         │
//     │  结果 = 100 = 4                         │
//     └─────────────────────────────────────────┘
//
//     为什么按位与会失去低位？
//     ┌─────────────────────────────────────────┐
//     │  在区间 [left, right] 中，最低几位     │
//     │  会同时出现0和1，按位与后变成0         │
//     │                                          │
//     │  只有公共前缀部分能保留                 │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(log n)
// 空间复杂度：O(1)
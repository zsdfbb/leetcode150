// LeetCode 69. x 的平方根 (Sqrt(x))
//
// 题目描述：
// 给你一个非负整数 x ，计算并返回 x 的 算术平方根。
// 返回的结果是一个整数，只保留整数部分，小数部分将被舍去。
//
// 示例：
// 输入：x = 8
// 输出：2

struct Solution;

impl Solution {
    pub fn my_sqrt(x: i32) -> i32 {
        if x < 2 {
            return x;
        }

        // 用 i64 避免 mid*mid 溢出
        let (mut left, mut right) = (1i64, x as i64 / 2);
        while left <= right {
            let mid = (left + right) / 2;
            let sq = mid * mid;
            if sq == x as i64 {
                return mid as i32;
            } else if sq < x as i64 {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        right as i32
    }
}

fn main() {
    assert_eq!(Solution::my_sqrt(4), 2);
    println!("✓ 测试1通过: sqrt(4) = 2");

    assert_eq!(Solution::my_sqrt(8), 2);
    println!("✓ 测试2通过: sqrt(8) = 2");

    assert_eq!(Solution::my_sqrt(0), 0);
    println!("✓ 测试3通过: sqrt(0) = 0");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 二分查找。在 [1, x/2] 范围内查找。
//
// 图示：
//
//     x = 8
//
//     ┌─────────────────────────────────────────┐
//     │  left=1, right=4                       │
//     │  mid=2, 2*2=4 < 8, left=3             │
//     │  mid=3, 3*3=9 > 8, right=2            │
//     │  left > right, 返回 right=2           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(log n)
// 空间复杂度：O(1)
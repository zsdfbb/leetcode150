// LeetCode 209. 长度最小的子数组 (Minimum Size Subarray Sum)
//
// 题目描述：
// 给定一个含有 n 个正整数的数组和一个正整数 target。
// 找出该数组中满足其和 ≥ target 的长度最小的连续子数组 [numsl, numsl+1, ..., numsr-1, numsr]，并返回其长度。
//
// 示例：
// 输入：target = 7, nums = [2,3,1,2,4,3]
// 输出：2

struct Solution;

impl Solution {
    pub fn min_sub_array_len(target: i32, nums: Vec<i32>) -> i32 {
        let mut left = 0usize;
        let mut total = 0i32;
        let mut min_len = usize::MAX;

        for right in 0..nums.len() {
            total += nums[right];
            while total >= target {
                min_len = min_len.min(right - left + 1);
                total -= nums[left];
                left += 1;
            }
        }

        if min_len == usize::MAX { 0 } else { min_len as i32 }
    }
}

fn main() {
    assert_eq!(Solution::min_sub_array_len(7, vec![2, 3, 1, 2, 4, 3]), 2);
    println!("✓ 测试1通过");

    assert_eq!(Solution::min_sub_array_len(4, vec![1, 4, 4]), 1);
    println!("✓ 测试2通过");

    assert_eq!(Solution::min_sub_array_len(11, vec![1, 1, 1, 1, 1, 1, 1, 1]), 0);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 滑动窗口。扩展右边界累加，超过target时收缩左边界。
//
// 图示：
//
//     target = 7, nums = [2, 3, 1, 2, 4, 3]
//
//     ┌─────────────────────────────────────────┐
//     │  右扩 [2,3,1,2] sum=8 >= 7            │
//     │  收缩 [3,1,2] sum=6 < 7              │
//     │  右扩 [3,1,2,4] sum=10 >= 7           │
//     │  收缩 [1,2,4] sum=7 >= 7, len=3      │
//     │  收缩 [2,4] sum=6 < 7                │
//     │  右扩 [2,4,3] sum=9 >= 7, len=3      │
//     │  收缩 [4,3] sum=7 >= 7, len=2        │
//     │                                          │
//     │  最小长度 = 2 ([4,3] 或 [2,4,3]前)   │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
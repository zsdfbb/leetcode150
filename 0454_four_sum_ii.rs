// LeetCode 454. 四数相加 II (4Sum II)
//
// 题目描述：
// 给你四个整数数组 nums1、nums2、nums3 和 nums4，数组长度都是 n，
// 请你返回有多少元组 (i, j, k, l) 使得 nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0。
//
// 示例：
// 输入：nums1 = [1,2], nums2 = [-2,-1], nums3 = [-1,2], nums4 = [0,2]
// 输出：2

use std::collections::HashMap;

struct Solution;

impl Solution {
    pub fn four_sum_count(
        nums1: Vec<i32>,
        nums2: Vec<i32>,
        nums3: Vec<i32>,
        nums4: Vec<i32>,
    ) -> i32 {
        let mut ab_sum: HashMap<i32, i32> = HashMap::new();
        for a in &nums1 {
            for b in &nums2 {
                *ab_sum.entry(a + b).or_insert(0) += 1;
            }
        }

        let mut ans = 0i64;
        for c in &nums3 {
            for d in &nums4 {
                ans += *ab_sum.get(&(-(c + d))).unwrap_or(&0) as i64;
            }
        }
        ans as i32
    }
}

fn main() {
    assert_eq!(
        Solution::four_sum_count(vec![1, 2], vec![-2, -1], vec![-1, 2], vec![0, 2]),
        2
    );
    println!("✓ 测试通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 分组+哈希。将四个数组分成两组，统计前两组的和，再查找后两组的互补值。
//
// 图示：
//
//     nums1 = [1, 2], nums2 = [-2, -1]
//     nums3 = [-1, 2], nums4 = [0, 2]
//
//     ┌─────────────────────────────────────────┐
//     │  第1组 (nums1+nums2) 所有和：          │
//     │  1+(-2) = -1                           │
//     │  1+(-1) = 0                            │
//     │  2+(-2) = 0                            │
//     │  2+(-1) = 1                            │
//     │                                          │
//     │  ab_sum = {-1:1, 0:2, 1:1}             │
//     │                                          │
//     │  第2组 (nums3+nums4) 查找互补：        │
//     │  (-1)+0 = -1, 找 1 → 有1个            │
//     │  (-1)+2 = 1, 找 -1 → 有1个            │
//     │  2+0 = 2, 找 -2 → 没有                │
//     │  2+2 = 4, 找 -4 → 没有                │
//     │                                          │
//     │  总计 = 1 + 1 = 2                       │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n²)
// 空间复杂度：O(n²)
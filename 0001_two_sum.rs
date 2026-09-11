// LeetCode 1. 两数之和 (Two Sum) - 哈希表解法
//
// 题目描述：
// 给定一个整数数组 nums 和一个整数目标值 target，
// 请你在该数组中找出和为目标值的那两个整数，并返回它们的数组下标。
//
// 示例：
// 输入：nums = [2, 7, 11, 15], target = 9
// 输出：[0, 1]

use std::collections::HashMap;

struct Solution;

impl Solution {
    pub fn two_sum(nums: Vec<i32>, target: i32) -> Vec<i32> {
        let mut map = HashMap::new();
        for (i, &num) in nums.iter().enumerate() {
            let complement = target - num;
            if let Some(&j) = map.get(&complement) {
                return vec![j, i as i32];
            }
            map.insert(num, i as i32);
        }
        vec![]
    }
}

fn main() {
    assert_eq!(Solution::two_sum(vec![2, 7, 11, 15], 9), vec![0, 1]);
    println!("✓ 测试1通过");

    assert_eq!(Solution::two_sum(vec![3, 2, 4], 6), vec![1, 2]);
    println!("✓ 测试2通过");

    assert_eq!(Solution::two_sum(vec![3, 3], 6), vec![0, 1]);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 一边遍历一边存储。对于当前元素，查找是否已经存在互补值。
//
// 图示：
//
//     nums = [2, 7, 11, 15], target = 9
//
//     ┌─────────────────────────────────────┐
//     │  i=0: num=2                        │
//     │  complement = 9-2 = 7              │
//     │  hash_map = {} → 没找到            │
//     │  存入: {2: 0}                       │
//     │                                      │
//     │  i=1: num=7                        │
//     │  complement = 9-7 = 2              │
//     │  hash_map = {2: 0} → 找到！        │
//     │  返回 [0, 1]                        │
//     └─────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
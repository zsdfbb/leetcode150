// LeetCode 34. 在排序数组中查找元素的第一个和最后一个位置 (Find First and Last Position of Element in Sorted Array)
//
// 题目描述：
// 给你一个按照非递减顺序排列的整数数组 nums，和一个目标值 target。请你找出给定目标值在数组中的开始位置和结束位置。
//
// 示例：
// 输入：nums = [5,7,7,8,8,10], target = 8
// 输出：[3,4]

struct Solution;

impl Solution {
    fn find_left(nums: &[i32], target: i32) -> i32 {
        let mut left = 0i32;
        let mut right = nums.len() as i32 - 1;
        while left <= right {
            let mid = left + (right - left) / 2;
            if nums[mid as usize] < target {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        left
    }

    fn find_right(nums: &[i32], target: i32) -> i32 {
        let mut left = 0i32;
        let mut right = nums.len() as i32 - 1;
        while left <= right {
            let mid = left + (right - left) / 2;
            if nums[mid as usize] <= target {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        right
    }

    pub fn search_range(nums: Vec<i32>, target: i32) -> Vec<i32> {
        if nums.is_empty() {
            return vec![-1, -1];
        }
        let left = Self::find_left(&nums, target);
        let right = Self::find_right(&nums, target);

        if left <= right {
            vec![left, right]
        } else {
            vec![-1, -1]
        }
    }
}

fn main() {
    assert_eq!(Solution::search_range(vec![5, 7, 7, 8, 8, 10], 8), vec![3, 4]);
    println!("✓ 测试1通过");

    assert_eq!(Solution::search_range(vec![5, 7, 7, 8, 8, 10], 6), vec![-1, -1]);
    println!("✓ 测试2通过");

    assert_eq!(Solution::search_range(vec![], 0), vec![-1, -1]);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 两次二分查找，分别找左边界和右边界。
//
// 图示：
//
//     nums = [5, 7, 7, 8, 8, 10], target = 8
//
//     ┌─────────────────────────────────────────┐
//     │  找左边界（第一个8）：                 │
//     │  5  7  7  8  8  10                     │
//     │  ↑        ↑                             │
//     │  L        M                             │
//     │  nums[M]=8 >= target, R=M-1           │
//     │                                          │
//     │  最终 left=3 (第一个8的位置)           │
//     │                                          │
//     │  找右边界（最后一个8）：               │
//     │  5  7  7  8  8  10                     │
//     │           ↑     ↑                       │
//     │           L     R                       │
//     │  nums[M]=8 <= target, L=M+1           │
//     │                                          │
//     │  最终 right=4 (最后一个8的位置)        │
//     │                                          │
//     │  结果: [3, 4]                           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(log n)
// 空间复杂度：O(1)
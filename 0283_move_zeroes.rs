// LeetCode 283. 移动零 (Move Zeroes)
//
// 题目描述：
// 给定一个数组 nums，编写一个函数将所有 0 移动到数组的末尾，同时保持非零元素的相对顺序。
//
// 示例：
// 输入：nums = [0,1,0,3,12]
// 输出：[1,3,12,0,0]

struct Solution;

impl Solution {
    pub fn move_zeroes(nums: &mut Vec<i32>) {
        let mut slow = 0;

        for fast in 0..nums.len() {
            if nums[fast] != 0 {
                nums.swap(slow, fast);
                slow += 1;
            }
        }
    }
}

fn main() {
    let mut nums = vec![0, 1, 0, 3, 12];
    Solution::move_zeroes(&mut nums);
    assert_eq!(nums, vec![1, 3, 12, 0, 0]);
    println!("✓ 测试1通过");

    let mut nums = vec![0];
    Solution::move_zeroes(&mut nums);
    assert_eq!(nums, vec![0]);
    println!("✓ 测试2通过");

    let mut nums = vec![2, 1];
    Solution::move_zeroes(&mut nums);
    assert_eq!(nums, vec![2, 1]);
    println!("✓ 测试3通过: 无零元素保持相对顺序");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针。slow 指向下一个非零元素应该放的位置。
//
// 图示：
//
//     nums = [0, 1, 0, 3, 12]
//
//     ┌─────────────────────────────────────────┐
//     │  fast=0: 0, 跳过                       │
//     │  fast=1: 1 ≠ 0, 交换 nums[0]和nums[1] │
//     │          [1, 0, 0, 3, 12], slow=1      │
//     │  fast=2: 0, 跳过                       │
//     │  fast=3: 3 ≠ 0, 交换 nums[1]和nums[3] │
//     │          [1, 3, 0, 0, 12], slow=2      │
//     │  fast=4: 12 ≠ 0, 交换 nums[2]和nums[4]│
//     │          [1, 3, 12, 0, 0], slow=3      │
//     │                                          │
//     │  结果: [1, 3, 12, 0, 0]                │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
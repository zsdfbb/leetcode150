// LeetCode 238. 除自身以外数组的乘积 (Product of Array Except Self)
//
// 题目描述：
// 给你一个整数数组 nums，返回数组 answer，其中 answer[i] 等于 nums 中除 nums[i] 之外其余各元素的乘积。
// 不能使用除法。
//
// 示例：
// 输入：nums = [1,2,3,4]
// 输出：[24,12,8,6]

struct Solution;

impl Solution {
    pub fn product_except_self(nums: Vec<i32>) -> Vec<i32> {
        let n = nums.len();
        let mut result = vec![1; n];

        let mut left = 1;
        for i in 0..n {
            result[i] = left;
            left *= nums[i];
        }

        let mut right = 1;
        for i in (0..n).rev() {
            result[i] *= right;
            right *= nums[i];
        }

        result
    }
}

fn main() {
    assert_eq!(Solution::product_except_self(vec![1, 2, 3, 4]), vec![24, 12, 8, 6]);
    println!("✓ 测试1通过: [1,2,3,4] -> [24,12,8,6]");

    assert_eq!(Solution::product_except_self(vec![-1, 1, 0, -3, 3]), vec![0, 0, 9, 0, 0]);
    println!("✓ 测试2通过: [-1,1,0,-3,3] -> [0,0,9,0,0]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 两次遍历。第一次存左边乘积，第二次乘上右边乘积。
//
// 图示：
//
//     nums = [1, 2, 3, 4]
//
//     ┌─────────────────────────────────────────┐
//     │  第1遍(左乘积):                        │
//     │  result = [1, 1, 2, 6]                │
//     │                                          │
//     │  第2遍(乘右乘积):                      │
//     │  result[3] = 6 × 1 = 6                │
//     │  result[2] = 2 × 4 = 8                │
//     │  result[1] = 1 × 12 = 12              │
//     │  result[0] = 1 × 24 = 24              │
//     │                                          │
//     │  结果: [24, 12, 8, 6]                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1) 不计输出数组
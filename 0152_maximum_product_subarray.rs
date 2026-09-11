// LeetCode 152. 乘积最大子数组 (Maximum Product Subarray)
//
// 题目描述：
// 给你一个整数数组 nums，请你找出数组中乘积最大的非空连续子数组（该子数组中至少包含一个数字），
// 并返回该子数组所对应的乘积。
//
// 示例：
// 输入：nums = [2,3,-2,4]
// 输出：6

struct Solution;

impl Solution {
    pub fn max_product(nums: Vec<i32>) -> i32 {
        let mut result = nums[0];
        let (mut cur_min, mut cur_max) = (1i32, 1i32);

        for &num in &nums {
            // 先取旧值, 避免 cur_min/cur_max 互相影响
            let temp = cur_max * num;
            let t2 = cur_min * num;

            cur_max = num.max(temp).max(t2);
            cur_min = num.min(temp).min(t2);
            result = result.max(cur_max);
        }
        result
    }
}

fn main() {
    assert_eq!(Solution::max_product(vec![2, 3, -2, 4]), 6);
    println!("✓ 测试1通过: [2,3,-2,4] = 6");

    assert_eq!(Solution::max_product(vec![-2, 0, -1]), 0);
    println!("✓ 测试2通过: [-2,0,-1] = 0");

    assert_eq!(Solution::max_product(vec![-2]), -2);
    println!("✓ 测试3通过: [-2] = -2");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 动态规划，同时维护最大值和最小值（负数可能翻转）。
//
// 图示：
//
//     nums = [2, 3, -2, 4]
//
//     ┌─────────────────────────────────────────┐
//     │  num=2:  cur_max=2,  cur_min=2         │
//     │  num=3:  cur_max=6,  cur_min=2         │
//     │  num=-2: cur_max=-2, cur_min=-12       │
//     │          (3*-2=-6 < 2*-2=-4 < 6)       │
//     │  num=4:  cur_max=4,  cur_min=-48       │
//     │          (-2*4=-8 > -12*4=-48)         │
//     │                                          │
//     │  结果: max(2, 6, 6, 4) = 6             │
//     └─────────────────────────────────────────┘
//
//     为什么需要维护最小值？
//     ┌─────────────────────────────────────────┐
//     │  负数 × 负数 = 正数                    │
//     │  当前最小的负数 × 下一个负数可能最大   │
//     │                                          │
//     │  例如: [-2, -3]                         │
//     │  -2 × -3 = 6 (最大乘积)               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
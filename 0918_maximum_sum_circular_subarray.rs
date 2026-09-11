// LeetCode 918. 环形子数组的最大和 (Maximum Sum Circular Subarray)
//
// 题目描述：
// 给定一个长度为 n 的环形整数数组 nums ，返回 nums 的非空子数组能获得的最大和。
// 环形数组意味着数组的末端与数组的开端相连。
// （形式上，nums[i] 的下一个元素是 nums[(i+1) % n]，nums[i] 的前一个元素是 nums[(i-1+n) % n]）
//
// 示例：
// 输入：nums = [1,-2,3,-2]
// 输出：3
// 解释：从子数组 [3] 得到最大和 3
//
// 输入：nums = [5,-3,5]
// 输出：10
// 解释：从子数组 [5,5] 得到最大和 5+5=10（首尾相连）
//
// 输入：nums = [-3,-2,-3]
// 输出：-2
// 解释：从子数组 [-2] 得到最大和 -2（全负时不能空选）

struct Solution;

impl Solution {
    pub fn max_subarray_sum_circular(nums: Vec<i32>) -> i32 {
        // Kadane 同时求最大子数组和 与 最小子数组和
        let mut total = nums[0] as i64;
        let mut cur_max = nums[0] as i64;
        let mut max_end = nums[0] as i64;
        let mut cur_min = nums[0] as i64;
        let mut min_end = nums[0] as i64;

        for &x in &nums[1..] {
            let x = x as i64;
            total += x;

            max_end = x.max(max_end + x);
            cur_max = cur_max.max(max_end);

            min_end = x.min(min_end + x);
            cur_min = cur_min.min(min_end);
        }

        // 跨边界的最大和 = total - 最小子数组和
        // 但若最小子数组和 == total（全负数），则不能用跨边界解
        if cur_min == total {
            return cur_max as i32;
        }
        cur_max.max(total - cur_min) as i32
    }
}

fn main() {
    assert_eq!(Solution::max_subarray_sum_circular(vec![1, -2, 3, -2]), 3);
    println!("✓ 测试1通过: [1,-2,3,-2] = 3");

    assert_eq!(Solution::max_subarray_sum_circular(vec![5, -3, 5]), 10);
    println!("✓ 测试2通过: [5,-3,5] = 10（环形 5+5）");

    assert_eq!(Solution::max_subarray_sum_circular(vec![-3, -2, -3]), -2);
    println!("✓ 测试3通过: [-3,-2,-3] = -2（全负特判）");

    assert_eq!(Solution::max_subarray_sum_circular(vec![5, 5, 5, 5]), 20);
    println!("✓ 测试4通过: 全正 = 全和 20");

    assert_eq!(Solution::max_subarray_sum_circular(vec![1]), 1);
    println!("✓ 测试5通过: 单元素 = 1");

    assert_eq!(Solution::max_subarray_sum_circular(vec![-5]), -5);
    println!("✓ 测试6通过: 单元素负 = -5");

    assert_eq!(Solution::max_subarray_sum_circular(vec![3, -1, 2, -1]), 4);
    println!("✓ 测试7通过: [3,-1,2,-1] = 4（3+(-1)+2）");

    assert_eq!(Solution::max_subarray_sum_circular(vec![-2, 0, -1]), 0);
    println!("✓ 测试8通过: 含 0 全局 = 0");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 环形子数组的最大和分两种情况：
//     1. 不跨边界  → 标准 Kadane
//     2. 跨边界    → 等于 total - 最小子数组和
//        （因为跨边界相当于"去掉中间一段"，剩下的两端拼起来就是环形子数组）
//
// 全负数特判：
//     当所有数都 ≤ 0 时，"跨边界"解 = total - cur_min = total - total = 0，
//     但我们不能空选子数组，所以必须返回 cur_max（即最大元素本身）。
//     检测条件：cur_min == total。
//
// 图示（用例 [5, -3, 5]）：
//
//     ┌──────────────────────────────────────────────┐
//     │  nums  = [5, -3, 5]                          │
//     │  total = 7                                   │
//     │                                              │
//     │  Kadane 最大子数组：                          │
//     │    5 → 5                                      │
//     │    5 + (-3) = 2                              │
//     │    max(2, -3) = 2 → cur_max = 5              │
//     │    2 + 5 = 7  → cur_max = 7                  │
//     │                                              │
//     │  Kadane 最小子数组：                          │
//     │    5 → 5,  cur_min = 5                       │
//     │    5 + (-3) = 2, min(2, -3) = -3             │
//     │    cur_min = -3                              │
//     │    -3 + 5 = 2,  min(2, 2) = 2               │
//     │    cur_min = -3                              │
//     │                                              │
//     │  跨边界 = 7 - (-3) = 10                       │
//     │  不跨边界 = 7                                │
//     │  答案 = max(7, 10) = 10                       │
//     └──────────────────────────────────────────────┘
//
//     等价于"丢掉中间 -3，保留 [5] 和 [5] 拼起来"。
//
// 时间复杂度：O(n) — 一次遍历
// 空间复杂度：O(1)
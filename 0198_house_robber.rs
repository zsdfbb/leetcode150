// LeetCode 198. 打家劫舍 (House Robber)
//
// 题目描述：
// 你是一个专业的小偷，计划偷窃沿街的房屋。每间房内都藏有一定的现金。
// 相邻的房屋装有相互连通的防盗系统——如果两间相邻的房屋在同一晚上被小偷闯入，系统会自动报警。
// 给定一个代表每个房屋存放金额的数组 nums，计算你在不触动警报装置的情况下，能够盗取的最高金额。
//
// 示例：
// 输入：nums = [1,2,3,1]
// 输出：4

struct Solution;

impl Solution {
    pub fn rob(nums: Vec<i32>) -> i32 {
        let (mut prev2, mut prev1) = (0, 0);

        for &num in &nums {
            let next = prev1.max(prev2 + num);
            prev2 = prev1;
            prev1 = next;
        }

        prev1
    }
}

fn main() {
    assert_eq!(Solution::rob(vec![1, 2, 3, 1]), 4);
    println!("✓ 测试1通过");

    assert_eq!(Solution::rob(vec![2, 7, 9, 3, 1]), 12);
    println!("✓ 测试2通过");

    assert_eq!(Solution::rob(vec![5]), 5);
    println!("✓ 测试3通过: 单房间");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 动态规划。dp[i] = max(dp[i-1], dp[i-2] + nums[i])
//
// 图示：
//
//     nums = [1, 2, 3, 1]
//
//     ┌─────────────────────────────────────────┐
//     │  dp[0] = 1                              │
//     │  dp[1] = max(1, 2) = 2                │
//     │  dp[2] = max(2, 1+3) = 4              │
//     │  dp[3] = max(4, 2+1) = 4              │
//     │                                          │
//     │  结果: 4 (偷第1和第3间)               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
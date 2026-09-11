// LeetCode 322. 零钱兑换 (Coin Change)
//
// 题目描述：
// 给你一个整数数组 coins，表示不同面额的硬币；以及一个整数 amount，表示总金额。
// 计算并返回可以凑成总金额所需的最少的硬币个数。
//
// 示例：
// 输入：coins = [1, 2, 5], amount = 11
// 输出：3

struct Solution;

impl Solution {
    pub fn coin_change(coins: Vec<i32>, amount: i32) -> i32 {
        let amount = amount as usize;
        // dp[i] 表示凑成金额 i 的最少硬币数，初始化为不可能值 amount+1（相当于无穷大）
        let mut dp = vec![amount + 1; amount + 1];
        dp[0] = 0;

        for i in 1..=amount {
            for &coin in &coins {
                let c = coin as usize;
                if c <= i && dp[i - c] != amount + 1 {
                    dp[i] = dp[i].min(dp[i - c] + 1);
                }
            }
        }

        if dp[amount] > amount {
            -1
        } else {
            dp[amount] as i32
        }
    }
}

fn main() {
    assert_eq!(Solution::coin_change(vec![1, 2, 5], 11), 3);
    println!("✓ 测试1通过");

    assert_eq!(Solution::coin_change(vec![2], 3), -1);
    println!("✓ 测试2通过");

    assert_eq!(Solution::coin_change(vec![1], 0), 0);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 完全背包问题。dp[i] 表示凑成金额 i 的最少硬币数。
//
// 图示：
//
//     coins = [1, 2, 5], amount = 11
//
//     ┌─────────────────────────────────────────┐
//     │  dp[0] = 0                              │
//     │  dp[1] = 1 (1)                         │
//     │  dp[2] = 1 (2)                         │
//     │  dp[3] = 2 (1+2)                       │
//     │  dp[4] = 2 (2+2)                       │
//     │  dp[5] = 1 (5)                         │
//     │  ...                                    │
//     │  dp[11] = 3 (5+5+1)                    │
//     │                                          │
//     │  结果: 3                                │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(amount × n)，n是硬币种类数
// 空间复杂度：O(amount)
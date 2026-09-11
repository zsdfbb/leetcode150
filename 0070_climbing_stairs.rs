// LeetCode 70. 爬楼梯 (Climbing Stairs)
//
// 题目描述：
// 假设你正在爬楼梯。需要 n 阶你才能到达楼顶。每次你可以爬 1 或 2 个台阶。
// 你有多少种不同的方法可以爬到楼顶？
//
// 示例：
// 输入：n = 3
// 输出：3
// 解释：有三种方法可以爬到楼顶。
// 1. 1 阶 + 1 阶 + 1 阶
// 2. 1 阶 + 2 阶
// 3. 2 阶 + 1 阶

struct Solution;

impl Solution {
    pub fn climb_stairs(n: i32) -> i32 {
        if n <= 2 {
            return n;
        }

        let mut dp = vec![0; (n + 1) as usize];
        dp[1] = 1;
        dp[2] = 2;

        for i in 3..=n {
            dp[i as usize] = dp[i as usize - 1] + dp[i as usize - 2];
        }

        dp[n as usize]
    }
}

fn main() {
    assert_eq!(Solution::climb_stairs(2), 2);
    println!("✓ 测试1通过: n=2, 方法=2");

    assert_eq!(Solution::climb_stairs(3), 3);
    println!("✓ 测试2通过: n=3, 方法=3");

    assert_eq!(Solution::climb_stairs(5), 8);
    println!("✓ 测试3通过: n=5, 方法=8");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 动态规划。dp[i] = dp[i-1] + dp[i-2]，就是斐波那契数列。
//
// 图示：
//
//     n = 5
//
//     ┌─────────────────────────────────────────┐
//     │  阶梯:  1  2  3  4  5                  │
//     │  方法:  1  2  3  5  8                  │
//     │                                          │
//     │  dp[1] = 1 (从0到1: 1种)              │
//     │  dp[2] = 2 (从0到2: 1+1, 2)           │
//     │  dp[3] = dp[2] + dp[1] = 2+1 = 3     │
//     │  dp[4] = dp[3] + dp[2] = 3+2 = 5     │
//     │  dp[5] = dp[4] + dp[3] = 5+3 = 8     │
//     └─────────────────────────────────────────┘
//
//     为什么是斐波那契？
//     - 到达第 n 阶的方法 = 到达第 n-1 阶 + 到达第 n-2 阶
//     - 因为最后一步只能是 1 阶或 2 阶
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
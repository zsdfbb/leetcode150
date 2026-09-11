// LeetCode 494. 目标和 (Target Sum)
//
// 题目描述：
// 给你一个整数数组 nums 和一个整 target。你需要构建一个表达式，可以在 nums 中的每个整数前添加 '+' 或 '-'，
// 然后将它们串联起来构造一个新的表达式。返回可以构造 target 的表达式的数目。
//
// 示例：
// 输入：nums = [1,1,1,1,1], target = 3
// 输出：5

struct Solution;

impl Solution {
    pub fn find_target_sum_ways(nums: Vec<i32>, target: i32) -> i32 {
        let total: i32 = nums.iter().sum();

        if (total + target) % 2 != 0 || total + target < 0 {
            return 0;
        }

        let p = (total + target) / 2;
        let mut dp = vec![0i32; p as usize + 1];
        dp[0] = 1;

        for num in nums {
            let mut j = p;
            while j >= num {
                dp[j as usize] += dp[(j - num) as usize];
                j -= 1;
            }
        }

        dp[p as usize]
    }
}

fn main() {
    assert_eq!(Solution::find_target_sum_ways(vec![1, 1, 1, 1, 1], 3), 5);
    println!("✓ 测试1通过");

    assert_eq!(Solution::find_target_sum_ways(vec![1], 1), 1);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 转化为背包问题。设加号集合为P，减号集合为N，则 P-N=target, P+N=total，所以 P=(total+target)/2。
//
// 图示：
//
//     nums = [1,1,1,1,1], target = 3
//
//     ┌─────────────────────────────────────────┐
//     │  total = 5, P = (5+3)/2 = 4           │
//     │                                          │
//     │  问题转化为：选若干数使其和为4         │
//     │                                          │
//     │  组合：                                 │
//     │  [1,1,1,1] → +1+1+1+1-1 = 3          │
//     │  ...共5种                              │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n × P)
// 空间复杂度：O(P)
// LeetCode 416. 分割等和子集 (Partition Equal Subset Sum)
//
// 题目描述：
// 给你一个 只包含正整数 的 非空 数组 nums。请你判断是否可以将这个数组分割成两个子集，使得两个子集的元素和相等。
//
// 示例：
// 输入：nums = [1,5,11,5]
// 输出：true

struct Solution;

impl Solution {
    pub fn can_partition(nums: Vec<i32>) -> bool {
        let total: i32 = nums.iter().sum();
        if total % 2 != 0 {
            return false;                       // 和为奇数不可能平分
        }
        let target = (total / 2) as usize;
        let mut dp = vec![false; target + 1];
        dp[0] = true;

        for num in nums {
            let num = num as usize;
            if num > target {
                continue;                       // 单个数超过目标无法放入
            }
            // 倒序保证每个数只用一次 (0-1 背包)
            for j in (num..=target).rev() {
                if dp[j - num] {
                    dp[j] = true;
                }
            }
        }
        dp[target]
    }
}

fn main() {
    assert!(Solution::can_partition(vec![1, 5, 11, 5]));
    println!("✓ 测试1通过");

    assert!(!Solution::can_partition(vec![1, 2, 3, 5]));
    println!("✓ 测试2通过");

    assert!(!Solution::can_partition(vec![5]));
    println!("✓ 测试3通过: 单元素奇数");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 0-1背包。判断是否能从数组中选出若干数，使其和为 total/2。
//
// 图示：
//
//     nums = [1, 5, 11, 5], total = 22, target = 11
//
//     ┌─────────────────────────────────────────┐
//     │  dp[j] 表示能否组成和为 j             │
//     │                                          │
//     │  dp[0] = True                           │
//     │  num=1: dp[1]=True                     │
//     │  num=5: dp[5]=True, dp[6]=True        │
//     │  num=11: dp[11]=True                   │
//     │                                          │
//     │  结果: dp[11] = True                   │
//     │  子集: [1,5,5] 和 [11]                 │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n × target)
// 空间复杂度：O(target)
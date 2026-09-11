// LeetCode 78. 子集 (Subsets)
//
// 题目描述：
// 给你一个整数数组 nums，数组中的元素互不相同。返回该数组所有可能的子集。
//
// 示例：
// 输入：nums = [1,2,3]
// 输出：[[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]

struct Solution;

impl Solution {
    pub fn subsets(nums: Vec<i32>) -> Vec<Vec<i32>> {
        let mut result = Vec::new();
        let n = nums.len();

        // 状态压缩枚举：每个 bit 表示是否选取对应元素
        for mask in 0..(1 << n) {
            let mut sub = Vec::new();
            for (i, &v) in nums.iter().enumerate() {
                if mask & (1 << i) != 0 {
                    sub.push(v);
                }
            }
            result.push(sub);
        }

        result
    }
}

fn main() {
    let mut result = Solution::subsets(vec![1, 2, 3]);
    result.sort();
    assert_eq!(result.len(), 8);
    assert!(result.contains(&vec![]));
    assert!(result.contains(&vec![1, 2, 3]));
    assert!(result.contains(&vec![1, 3]));
    assert!(result.contains(&vec![2, 3]));
    println!("✓ 测试通过: nums=[1,2,3] 共8个子集");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 回溯法。每个元素有选或不选两种情况。
//
// 图示：
//
//     nums = [1, 2, 3]
//
//     ┌─────────────────────────────────────────┐
//     │  回溯树:                               │
//     │                                          │
//     │           [] → 加入结果                 │
//     │         / | \                           │
//     │        1  2  3                          │
//     │       /|  |                             │
//     │      2 3  3                             │
//     │      |                                   │
//     │      3                                   │
//     │                                          │
//     │  所有子集:                              │
//     │  [], [1], [1,2], [1,2,3],             │
//     │  [1,3], [2], [2,3], [3]               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(2^n)（本题另有版本用回溯法，此处用位运算枚举，效果等价）
// 空间复杂度：O(n)
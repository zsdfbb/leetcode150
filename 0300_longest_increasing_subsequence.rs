// LeetCode 300. 最长递增子序列 (Longest Increasing Subsequence)
//
// 题目描述：
// 给你一个整数数组 nums，找到其中最长严格递增子序列的长度。
//
// 示例：
// 输入：nums = [10,9,2,5,3,7,101,18]
// 输出：4

struct Solution;

impl Solution {
    // 在升序数组 tails 中找第一个 >= num 的位置（lower_bound）
    fn lower_bound(tails: &[i32], num: i32) -> usize {
        let (mut lo, mut hi) = (0usize, tails.len());
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if tails[mid] < num {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }

    pub fn length_of_lis(nums: Vec<i32>) -> i32 {
        let mut tails: Vec<i32> = Vec::new();

        for num in nums {
            let pos = Self::lower_bound(&tails, num);
            if pos == tails.len() {
                tails.push(num);
            } else {
                tails[pos] = num;
            }
        }

        tails.len() as i32
    }
}

fn main() {
    assert_eq!(Solution::length_of_lis(vec![10, 9, 2, 5, 3, 7, 101, 18]), 4);
    println!("✓ 测试1通过");

    assert_eq!(Solution::length_of_lis(vec![0, 1, 0, 3, 2, 3]), 4);
    println!("✓ 测试2通过");

    assert_eq!(Solution::length_of_lis(vec![7, 7, 7, 7, 7]), 1);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 贪心+二分查找。维护一个 tails 数组，tails[i] 表示长度为 i+1 的递增子序列的最小末尾元素。
//
// 图示：
//
//     nums = [10, 9, 2, 5, 3, 7, 101, 18]
//
//     ┌─────────────────────────────────────────┐
//     │  num=10: tails = [10]                  │
//     │  num=9:  tails = [9]    (替换10)       │
//     │  num=2:  tails = [2]    (替换9)        │
//     │  num=5:  tails = [2, 5] (追加)        │
//     │  num=3:  tails = [2, 3] (替换5)       │
//     │  num=7:  tails = [2, 3, 7] (追加)     │
//     │  num=101: tails = [2, 3, 7, 101] (追加)│
//     │  num=18: tails = [2, 3, 7, 18] (替换) │
//     │                                          │
//     │  最终长度 = 4                           │
//     │  一种LIS: [2, 3, 7, 18]               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n log n)
// 空间复杂度：O(n)
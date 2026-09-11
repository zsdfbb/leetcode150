// LeetCode 347. 前 K 个高频元素 (Top K Frequent Elements)
//
// 题目描述：
// 给你一个整数数组 nums 和一个整 k，请你返回其中出现频率前 k 高的元素。
//
// 示例：
// 输入：nums = [1,1,1,2,2,3], k = 2
// 输出：[1,2]

use std::collections::{BinaryHeap, HashMap};

struct Solution;

impl Solution {
    // 统计频率后放入最大堆，弹出前 k 个最大频率的元素
    pub fn top_k_frequent(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let mut count = HashMap::new();
        for n in nums {
            *count.entry(n).or_insert(0usize) += 1;
        }
        let mut heap = BinaryHeap::new();
        for (v, c) in count {
            heap.push((c, v));
        }
        let mut res = Vec::new();
        for _ in 0..k {
            if let Some((_, v)) = heap.pop() {
                res.push(v);
            }
        }
        res
    }
}

fn main() {
    let mut r = Solution::top_k_frequent(vec![1, 1, 1, 2, 2, 3], 2);
    r.sort();
    assert_eq!(r, vec![1, 2]);
    println!("✓ 测试1通过: [1,1,1,2,2,3] k=2 -> [1,2]");

    let r = Solution::top_k_frequent(vec![1], 1);
    assert_eq!(r, vec![1]);
    println!("✓ 测试2通过: [1] k=1 -> [1]");

    let r = Solution::top_k_frequent(vec![-1, -1], 1);
    assert_eq!(r, vec![-1]);
    println!("✓ 测试3通过: 负数值 [-1,-1] k=1 -> [-1]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 使用 HashMap 统计频率，然后用最大堆获取前K个高频元素。
//
// 图示：
//
//     nums = [1, 1, 1, 2, 2, 3], k = 2
//
//     ┌─────────────────────────────────────────┐
//     │  频率统计：                             │
//     │  {1: 3, 2: 2, 3: 1}                    │
//     │                                          │
//     │  最大堆（按频率）：                     │
//     │  push (3,1), (2,2), (1,3)              │
//     │  弹出前2个 → [1, 2]                    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n log k)
// 空间复杂度：O(n)
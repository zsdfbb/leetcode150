// LeetCode 189. 轮转数组 (Rotate Array) - v2
//
// 题目描述：
// 给你一个数组，将数组中的元素向右轮转 k 个位置，其中 k 是非负数。
//
// 示例：
// 输入：nums = [1,2,3,4,5,6,7], k = 3
// 输出：[5,6,7,1,2,3,4]

struct Solution;

impl Solution {
    pub fn rotate(nums: &mut Vec<i32>, k: i32) {
        let n = nums.len();
        if n <= 1 {
            return;
        }
        let k = (k % n as i32) as usize;

        nums.reverse();
        nums[..k].reverse();
        nums[k..].reverse();
    }
}

fn main() {
    let mut nums = vec![1, 2, 3, 4, 5, 6, 7];
    Solution::rotate(&mut nums, 3);
    assert_eq!(nums, vec![5, 6, 7, 1, 2, 3, 4]);
    println!("✓ 测试1通过");

    let mut nums = vec![-1, -100, 3, 99];
    Solution::rotate(&mut nums, 2);
    assert_eq!(nums, vec![3, 99, -1, -100]);
    println!("✓ 测试2通过");

    // k > n，取模
    let mut nums = vec![1, 2, 3];
    Solution::rotate(&mut nums, 6);
    assert_eq!(nums, vec![1, 2, 3]);
    println!("✓ 测试3通过: k > n 取模");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 三次翻转。先整体翻转，再分别翻转前k个和后n-k个。
//
// 图示：
//
//     nums = [1, 2, 3, 4, 5, 6, 7], k = 3
//
//     ┌─────────────────────────────────────────┐
//     │  第1步: 整体翻转                       │
//     │  [7, 6, 5, 4, 3, 2, 1]                │
//     │                                          │
//     │  第2步: 翻转前k=3个                    │
//     │  [5, 6, 7, 4, 3, 2, 1]                │
//     │                                          │
//     │  第3步: 翻转后n-k=4个                  │
//     │  [5, 6, 7, 1, 2, 3, 4]                │
//     │                                          │
//     │  结果: [5, 6, 7, 1, 2, 3, 4]          │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
// LeetCode 167. 两数之和 II - 输入有序数组 (Two Sum II - Input Array Is Sorted)
//
// 题目描述：
// 给你一个下标从 1 开始的整数数组 numbers，该数组已按非递减顺序排列。
// 请你从数组中找出两个数，满足它们的和等于目标数 target。
// 返回这两个数的下标 index1 和 index2（index1 < index2）。
//
// 示例：
// 输入：numbers = [2,7,11,15], target = 9
// 输出：[1,2]

struct Solution;

impl Solution {
    pub fn two_sum(numbers: Vec<i32>, target: i32) -> Vec<i32> {
        let (mut left, mut right) = (0usize, numbers.len() - 1);
        while left < right {
            let total = numbers[left] + numbers[right];
            if total == target {
                return vec![left as i32 + 1, right as i32 + 1];
            } else if total < target {
                left += 1;
            } else {
                right -= 1;
            }
        }
        vec![]
    }
}

fn main() {
    assert_eq!(Solution::two_sum(vec![2, 7, 11, 15], 9), vec![1, 2]);
    println!("✓ 测试1通过: [2,7,11,15], target=9 -> [1,2]");

    assert_eq!(Solution::two_sum(vec![2, 3, 4], 6), vec![1, 3]);
    println!("✓ 测试2通过: [2,3,4], target=6 -> [1,3]");

    assert_eq!(Solution::two_sum(vec![-1, 0], -1), vec![1, 2]);
    println!("✓ 测试3通过: [-1,0], target=-1 -> [1,2]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针。因为数组有序，根据当前和的大小移动指针。
//
// 图示：
//
//     numbers = [2, 7, 11, 15], target = 9
//
//     步骤1: left=0, right=3
//     ┌──────────────────────────────┐
//     │  2   7   11   15           │
//     │  ↑                   ↑      │
//     │  L                   R      │
//     │                              │
//     │  sum = 2 + 15 = 17 > 9     │
//     │  R--                         │
//     └──────────────────────────────┘
//
//     步骤2: left=0, right=2
//     ┌──────────────────────────────┐
//     │  2   7   11   15           │
//     │  ↑           ↑              │
//     │  L           R              │
//     │                              │
//     │  sum = 2 + 11 = 13 > 9     │
//     │  R--                         │
//     └──────────────────────────────┘
//
//     步骤3: left=0, right=1
//     ┌──────────────────────────────┐
//     │  2   7   11   15           │
//     │  ↑   ↑                      │
//     │  L   R                      │
//     │                              │
//     │  sum = 2 + 7 = 9 ✓         │
//     │  返回 [1, 2]                │
//     └──────────────────────────────┘
//
//     为什么移动指针？
//     - sum < target: 左指针右移，和会变大
//     - sum > target: 右指针左移，和会变小
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
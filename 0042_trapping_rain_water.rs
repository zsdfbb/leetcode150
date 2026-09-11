// LeetCode 42. 接雨水 (Trapping Rain Water)
//
// 题目描述：
// 给定 n 个非负整数表示每个宽度为 1 的柱子的高度图，计算按此排列的柱子，下雨之后能接多少水。
//
// 示例：
// 输入：height = [0,1,0,2,1,0,1,3,2,1,2,1]
// 输出：6

struct Solution;

impl Solution {
    pub fn trap(height: Vec<i32>) -> i32 {
        if height.is_empty() {
            return 0;
        }

        let (mut left, mut right) = (0usize, height.len() - 1);
        let (mut left_max, mut right_max) = (height[left], height[right]);
        let mut water = 0;

        while left < right {
            if left_max < right_max {
                left += 1;
                left_max = left_max.max(height[left]);
                water += left_max - height[left];
            } else {
                right -= 1;
                right_max = right_max.max(height[right]);
                water += right_max - height[right];
            }
        }

        water
    }
}

fn main() {
    assert_eq!(Solution::trap(vec![0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]), 6);
    println!("✓ 测试1通过");

    assert_eq!(Solution::trap(vec![4, 2, 0, 3, 2, 5]), 9);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针。维护左右最大高度，水位 = min(左最大, 右最大) - 当前高度。
//
// 图示：
//
//     height = [0,1,0,2,1,0,1,3,2,1,2,1]
//
//     ┌─────────────────────────────────────────┐
//     │  位置:  0 1 2 3 4 5 6 7 8 9 10 11     │
//     │  高度:  0 1 0 2 1 0 1 3 2 1 2  1      │
//     │  积水:  0 0 1 0 1 2 1 0 0 1 0  0      │
//     │                                          │
//     │  总积水 = 1+1+2+1+1 = 6               │
//     └─────────────────────────────────────────┘
//
//     双指针过程：
//     ┌─────────────────────────────────────────┐
//     │  left=0, right=11                      │
//     │  left_max=0, right_max=1              │
//     │                                          │
//     │  left_max < right_max → 移动left      │
//     │  left=1: left_max=1, 无积水           │
//     │  left=2: left_max=1, 积水=1-0=1      │
//     │  left=3: left_max=2, 无积水           │
//     │  ...                                    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
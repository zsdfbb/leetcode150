// LeetCode 11. 盛最多水的容器 (Container With Most Water)
//
// 题目描述：
// 给定一个长度为 n 的整数数组 height。其中 height[i] 表示第 i 条线的高度。
// 找出其中的两条线，使得它们与 x 轴共同构成的容器可以容纳最多的水。
// 返回容器可以储存的最大水量。
//
// 示例：
// 输入：height = [1,8,6,2,5,4,8,3,7]
// 输出：49

struct Solution;

impl Solution {
    pub fn max_area(height: Vec<i32>) -> i32 {
        let (mut left, mut right) = (0usize, height.len() - 1);
        let mut max_water = 0;

        while left < right {
            let h = height[left].min(height[right]);
            let water = h * (right - left) as i32;
            max_water = max_water.max(water);

            if height[left] < height[right] {
                left += 1;
            } else {
                right -= 1;
            }
        }
        max_water
    }
}

fn main() {
    assert_eq!(Solution::max_area(vec![1, 8, 6, 2, 5, 4, 8, 3, 7]), 49);
    println!("✓ 测试1通过");

    assert_eq!(Solution::max_area(vec![1, 1]), 1);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 双指针。每次移动较短的那条线，因为移动较长的不会增加面积。
//
// 图示：
//
//     height = [1, 8, 6, 2, 5, 4, 8, 3, 7]
//
//     ┌─────────────────────────────────────────┐
//     │  初始: left=0(1), right=8(7)          │
//     │  面积 = min(1,7) × 8 = 8             │
//     │                                          │
//     │  left++ (1→8): 面积=min(8,7)×7=49    │
//     │  right-- (7→3): 面积=min(8,3)×6=18   │
//     │  ...                                    │
//     │                                          │
//     │  最大面积 = 49                          │
//     └─────────────────────────────────────────┘
//
//     为什么移动较短的？
//     ┌─────────────────────────────────────────┐
//     │  面积 = min(h[L], h[R]) × (R-L)       │
//     │                                          │
//     │  如果 h[L] < h[R]:                     │
//     │  移动R: min不变, 宽度减小 → 面积减小  │
//     │  移动L: min可能增大, 宽度减小         │
//     │                                          │
//     │  所以移动较短的才可能增大面积         │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
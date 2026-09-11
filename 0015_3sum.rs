// LeetCode 15. 三数之和 (3Sum)
//
// 题目描述：
// 给你一个整数数组 nums，判断是否存在三元组 [nums[i], nums[j], nums[k]]
// 满足 i != j、i != k 且 j != k，同时还满足 nums[i] + nums[j] + nums[k] == 0。
// 返回所有和为 0 且不重复的三元组。
//
// 示例：
// 输入：nums = [-1, 0, 1, 2, -1, -4]
// 输出：[[-1, -1, 2], [-1, 0, 1]]

struct Solution;

impl Solution {
    pub fn three_sum(nums: Vec<i32>) -> Vec<Vec<i32>> {
        let mut nums = nums;
        nums.sort();
        let n = nums.len();
        let mut result = Vec::new();

        for i in 0..n.saturating_sub(2) {
            if i > 0 && nums[i] == nums[i - 1] {
                continue;
            }

            let (mut left, mut right) = (i + 1, n - 1);
            while left < right {
                let total = nums[i] + nums[left] + nums[right];

                if total == 0 {
                    result.push(vec![nums[i], nums[left], nums[right]]);
                    while left < right && nums[left] == nums[left + 1] {
                        left += 1;
                    }
                    while left < right && nums[right] == nums[right - 1] {
                        right -= 1;
                    }
                    left += 1;
                    right -= 1;
                } else if total < 0 {
                    left += 1;
                } else {
                    right -= 1;
                }
            }
        }
        result
    }
}

fn main() {
    let mut r = Solution::three_sum(vec![-1, 0, 1, 2, -1, -4]);
    r.sort();
    assert_eq!(r, vec![vec![-1, -1, 2], vec![-1, 0, 1]]);
    println!("✓ 测试1通过: [-1,0,1,2,-1,-4] -> [[-1,-1,2],[-1,0,1]]");

    let r = Solution::three_sum(vec![0, 1, 1]);
    assert_eq!(r, Vec::<Vec<i32>>::new());
    println!("✓ 测试2通过: [0,1,1] -> []");

    let r = Solution::three_sum(vec![0, 0, 0]);
    assert_eq!(r, vec![vec![0, 0, 0]]);
    println!("✓ 测试3通过: [0,0,0] -> [[0,0,0]]");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 排序 + 固定一个数 + 双指针找另外两个数。
//
// 图示：
//
//     nums = [-1, 0, 1, 2, -1, -4]
//     排序后: [-4, -1, -1, 0, 1, 2]
//
//     固定 i=0 (nums[i]=-4):
//     ┌─────────────────────────────────────┐
//     │  -4 -1 -1  0  1  2                │
//     │   i  L           R                │
//     │                                     │
//     │  -4 + (-1) + 2 = -3 < 0, L++     │
//     │  -4 + (-1) + 2 = -3 < 0, L++     │
//     │  -4 + 0 + 2 = -2 < 0, L++       │
//     │  -4 + 1 + 2 = -1 < 0, L++       │
//     │  L > R, 结束                       │
//     └─────────────────────────────────────┘
//
//     固定 i=1 (nums[i]=-1):
//     ┌─────────────────────────────────────┐
//     │  -4 -1 -1  0  1  2                │
//     │      i  L        R                │
//     │                                     │
//     │  -1 + (-1) + 2 = 0 ✓ → 记录       │
//     │  -1 + 0 + 2 = 1 > 0, R--         │
//     │  -1 + 0 + 1 = 0 ✓ → 记录       │
//     │  L > R, 结束                       │
//     └─────────────────────────────────────┘
//
// 去重技巧：
// 1. 外层循环：跳过相同的 nums[i]
// 2. 内层循环：找到答案后跳过相同的 left 和 right
//
// 时间复杂度：O(n²)
// 空间复杂度：O(1)（不算输出）
// LeetCode 35. 搜索插入位置 (Search Insert Position)
//
// 题目描述：
// 给定一个排序数组和一个目标值，在数组中找到目标值，并返回其索引。如果目标值不存在于数组中，返回它将会被按顺序插入的位置。
//
// 示例：
// 输入：nums = [1,3,5,6], target = 5
// 输出：2

struct Solution;

impl Solution {
    pub fn search_insert(nums: Vec<i32>, target: i32) -> i32 {
        let (mut left, mut right) = (0i32, nums.len() as i32 - 1);

        while left <= right {
            let mid = left + (right - left) / 2;
            if nums[mid as usize] == target {
                return mid;
            } else if nums[mid as usize] < target {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        left
    }
}

fn main() {
    assert_eq!(Solution::search_insert(vec![1, 3, 5, 6], 5), 2);
    println!("✓ 测试1通过");

    assert_eq!(Solution::search_insert(vec![1, 3, 5, 6], 2), 1);
    println!("✓ 测试2通过");

    assert_eq!(Solution::search_insert(vec![1, 3, 5, 6], 7), 4);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 标准二分查找，找不到时返回应该插入的位置。
//
// 图示：
//
//     nums = [1, 3, 5, 6], target = 2
//
//     ┌─────────────────────────────────────────┐
//     │  left=0, right=3, mid=1               │
//     │  nums[1]=3 > 2 → right=0              │
//     │                                          │
//     │  left=0, right=0, mid=0               │
//     │  nums[0]=1 < 2 → left=1              │
//     │                                          │
//     │  left=1 > right=0 → 结束              │
//     │  返回 left=1                           │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(log n)
// 空间复杂度：O(1)
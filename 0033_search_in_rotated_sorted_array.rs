// LeetCode 33. 搜索旋转排序数组 (Search in Rotated Sorted Array)
//
// 题目描述：
// 整数数组 nums 按升序排列，数组中的值互不相同。在传递给函数之前，nums 在预先未知的某个下标处进行了旋转。
// 给你旋转后的数组 nums 和一个整数 target，如果 nums 中存在这个目标值，则返回它的下标，否则返回 -1。
//
// 示例：
// 输入：nums = [4,5,6,7,0,1,2], target = 0
// 输出：4

struct Solution;

impl Solution {
    pub fn search(nums: Vec<i32>, target: i32) -> i32 {
        let mut left = 0i32;
        let mut right = nums.len() as i32 - 1;

        while left <= right {
            let mid = left + (right - left) / 2;
            if nums[mid as usize] == target {
                return mid;
            }

            if nums[left as usize] <= nums[mid as usize] {
                if nums[left as usize] <= target && target < nums[mid as usize] {
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            } else {
                if nums[mid as usize] < target && target <= nums[right as usize] {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }
        }

        -1
    }
}

fn main() {
    assert_eq!(Solution::search(vec![4, 5, 6, 7, 0, 1, 2], 0), 4);
    println!("✓ 测试1通过");

    assert_eq!(Solution::search(vec![4, 5, 6, 7, 0, 1, 2], 3), -1);
    println!("✓ 测试2通过");

    assert_eq!(Solution::search(vec![1], 0), -1);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 二分查找，但需要先判断哪一半是有序的。
//
// 图示：
//
//     nums = [4, 5, 6, 7, 0, 1, 2], target = 0
//
//     ┌─────────────────────────────────────────┐
//     │  初始: left=0, right=6, mid=3         │
//     │  nums[3]=7 > nums[0]=4 → 左半有序     │
//     │                                          │
//     │  target=0 < nums[0]=4                  │
//     │  target 不在左半有序区间                │
//     │  → 搜索右半: left=4                    │
//     │                                          │
//     │  left=4, right=6, mid=5               │
//     │  nums[5]=1 < nums[4]=0? 不，1>0       │
//     │  右半有序: [0,1,2]                     │
//     │  target=0 在 [0,1] 范围内             │
//     │  → right=4                             │
//     │                                          │
//     │  left=4, right=4, mid=4               │
//     │  nums[4]=0 == target → 返回4          │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(log n)
// 空间复杂度：O(1)
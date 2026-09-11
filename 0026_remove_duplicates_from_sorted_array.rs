// LeetCode 26. 删除有序数组中的重复项 (Remove Duplicates from Sorted Array)
//
// 题目描述：
// 给你一个升序排列的数组 nums，请你原地删除重复出现的元素，
// 使每个元素只出现一次，返回删除后数组的新长度。
//
// 示例：
// 输入：nums = [1,1,2]
// 输出：2, nums = [1,2]

struct Solution;

impl Solution {
    pub fn remove_duplicates(nums: &mut Vec<i32>) -> i32 {
        if nums.is_empty() {
            return 0;
        }

        let mut slow = 0usize;
        for fast in 1..nums.len() {
            if nums[fast] != nums[slow] {
                slow += 1;
                nums[slow] = nums[fast];
            }
        }

        (slow + 1) as i32
    }
}

fn main() {
    let mut nums = vec![1, 1, 2];
    let k = Solution::remove_duplicates(&mut nums) as usize;
    assert_eq!(k, 2);
    assert_eq!(&nums[..k], &[1, 2]);
    println!("✓ 测试1通过: [1,1,2] -> k=2, nums=[1,2]");

    let mut nums = vec![0, 0, 1, 1, 1, 2, 3, 3];
    let k = Solution::remove_duplicates(&mut nums) as usize;
    assert_eq!(k, 4);
    assert_eq!(&nums[..k], &[0, 1, 2, 3]);
    println!("✓ 测试2通过: [0,0,1,1,1,2,3,3] -> k=4, nums=[0,1,2,3]");

    let mut nums = vec![1];
    let k = Solution::remove_duplicates(&mut nums);
    assert_eq!(k, 1);
    println!("✓ 测试3通过: [1] -> k=1");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 快慢指针。快指针遍历数组，慢指针指向下一个不重复元素的位置。
//
// 图示：
//
//     nums = [0, 0, 1, 1, 1, 2, 3, 3]
//
//     初始: slow=0, fast=1
//     ┌──────────────────────────────────┐
//     │  0  0  1  1  1  2  3  3        │
//     │  S  F                           │
//     └──────────────────────────────────┘
//
//     fast=1: nums[1]=0 == nums[0]=0，跳过
//     fast=2: nums[2]=1 != nums[0]=0
//     ┌──────────────────────────────────┐
//     │  0  0  1  1  1  2  3  3        │
//     │  S     F                        │
//     │  ↓    (slow++)                  │
//     │  0  1  1  1  1  2  3  3        │
//     │     S     F                     │
//     └──────────────────────────────────┘
//
//     fast=3,4: nums[3,4]=1 == nums[1]=1，跳过
//     fast=5: nums[5]=2 != nums[1]=1
//     ┌──────────────────────────────────┐
//     │  0  1  1  1  1  2  3  3        │
//     │     S        F                  │
//     │     ↓    (slow++)               │
//     │  0  1  2  1  1  2  3  3        │
//     │        S     F                  │
//     └──────────────────────────────────┘
//
//     ... 继续直到 fast 遍历完
//
//     结果: [0, 1, 2, 3, ...], 返回长度 4
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)

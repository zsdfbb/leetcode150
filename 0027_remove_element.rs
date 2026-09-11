// LeetCode 27. 移除元素 (Remove Element)
//
// 题目描述：
// 给你一个数组 nums 和一个值 val，你需要原地移除所有数值等于 val 的元素，
// 并且不能使用额外的数组空间。返回移除后数组的新长度。
//
// 示例：
// 输入：nums = [3,2,2,3], val = 3
// 输出：2, nums = [2,2]

struct Solution;

impl Solution {
    pub fn remove_element(nums: &mut Vec<i32>, val: i32) -> i32 {
        let mut slow = 0usize;
        for fast in 0..nums.len() {
            if nums[fast] != val {
                nums[slow] = nums[fast];
                slow += 1;
            }
        }
        slow as i32
    }
}

fn main() {
    let mut nums = vec![3, 2, 2, 3];
    let k = Solution::remove_element(&mut nums, 3) as usize;
    assert_eq!(k, 2);
    let mut got = nums[..k].to_vec();
    got.sort();
    assert_eq!(got, vec![2, 2]);
    println!("✓ 测试1通过: nums=[3,2,2,3], val=3 -> k=2");

    let mut nums = vec![0, 1, 2, 2, 3, 0, 4, 2];
    let k = Solution::remove_element(&mut nums, 2) as usize;
    assert_eq!(k, 5);
    let mut got = nums[..k].to_vec();
    got.sort();
    assert_eq!(got, vec![0, 0, 1, 3, 4]);
    println!("✓ 测试2通过: nums=[0,1,2,2,3,0,4,2], val=2 -> k=5");

    let mut nums = vec![1, 1, 1];
    let k = Solution::remove_element(&mut nums, 1);
    assert_eq!(k, 0);
    println!("✓ 测试3通过: nums=[1,1,1], val=1 -> k=0");

    let mut nums = vec![1, 2, 3];
    let k = Solution::remove_element(&mut nums, 4);
    assert_eq!(k, 3);
    println!("✓ 测试4通过: nums=[1,2,3], val=4 -> k=3");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 使用快慢指针。快指针遍历原数组，慢指针指向下一个要填充的位置。
//
// 图示：
//
//     nums = [3, 2, 2, 3], val = 3
//
//     步骤1: fast=0, nums[0]=3 == val，跳过
//     ┌──────────────────────┐
//     │  3  2  2  3         │
//     │  ↑                  │
//     │  F                  │
//     │  S                  │
//     └──────────────────────┘
//
//     步骤2: fast=1, nums[1]=2 != val，保留
//     ┌──────────────────────┐
//     │  3  2  2  3         │
//     │     ↑               │
//     │     F               │
//     │  ↑  ← 复制          │
//     │  S                  │
//     └──────────────────────┘
//     nums[0] = nums[1] = 2
//
//     步骤3: fast=2, nums[2]=2 != val，保留
//     ┌──────────────────────┐
//     │  2  2  2  3         │
//     │        ↑            │
//     │        F            │
//     │     ↑  ← 复制       │
//     │     S               │
//     └──────────────────────┘
//     nums[1] = nums[2] = 2
//
//     步骤4: fast=3, nums[3]=3 == val，跳过
//     ┌──────────────────────┐
//     │  2  2  2  3         │
//     │           ↑         │
//     │           F         │
//     │     S (结束)        │
//     └──────────────────────┘
//
//     结果: [2, 2, ...], 返回长度 2
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)

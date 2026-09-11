// LeetCode 80. 删除有序数组中的重复项 II (Remove Duplicates from Sorted Array II)
//
// 题目描述：
// 给你一个升序排列的数组 nums，请你原地删除重复出现的元素，
// 使每个元素最多出现两次，返回删除后数组的新长度。
//
// 示例：
// 输入：nums = [1,1,1,2,2,3]
// 输出：5, nums = [1,1,2,2,3]

struct Solution;

impl Solution {
    pub fn remove_duplicates(nums: &mut Vec<i32>) -> i32 {
        let n = nums.len();
        if n <= 2 {
            return n as i32;
        }

        let mut slow = 2;
        for fast in 2..n {
            if nums[fast] != nums[slow - 2] {
                nums[slow] = nums[fast];
                slow += 1;
            }
        }

        slow as i32
    }
}

fn main() {
    let mut n1 = vec![1, 1, 1, 2, 2, 3];
    let k = Solution::remove_duplicates(&mut n1);
    assert_eq!(k, 5);
    assert_eq!(n1[..k as usize], [1, 1, 2, 2, 3]);
    println!("✓ 测试1通过: [1,1,1,2,2,3] -> k=5, nums=[1,1,2,2,3]");

    let mut n2 = vec![0, 0, 1, 1, 1, 1, 2, 3, 3];
    let k = Solution::remove_duplicates(&mut n2);
    assert_eq!(k, 7);
    assert_eq!(n2[..k as usize], [0, 0, 1, 1, 2, 3, 3]);
    println!("✓ 测试2通过: [0,0,1,1,1,1,2,3,3] -> k=7");

    let mut n3 = vec![1, 1];
    let k = Solution::remove_duplicates(&mut n3);
    assert_eq!(k, 2);
    println!("✓ 测试3通过: [1,1] -> k=2");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 快慢指针，但需要检查当前位置与慢指针前两个位置是否相同。
//
// 图示：
//
//     nums = [1, 1, 1, 2, 2, 3]
//
//     初始: slow=2, fast=2
//     ┌──────────────────────────────┐
//     │  1  1  1  2  2  3          │
//     │  0  1  S  F                │
//     └──────────────────────────────┘
//
//     fast=2: nums[2]=1, nums[slow-2]=nums[0]=1
//     相同！说明已经有2个1了，跳过
//
//     fast=3: nums[3]=2, nums[slow-2]=nums[0]=1
//     不同！可以保留
//     ┌──────────────────────────────┐
//     │  1  1  1  2  2  3          │
//     │  0  1  S  F                │
//     │     (slow++)               │
//     │  1  1  2  2  2  3          │
//     │     0  1  S  F             │
//     └──────────────────────────────┘
//
//     fast=4: nums[4]=2, nums[slow-2]=nums[1]=1
//     不同！保留
//     ┌──────────────────────────────┐
//     │  1  1  2  2  2  3          │
//     │     0  1  S  F             │
//     │        (slow++)            │
//     │  1  1  2  2  2  3          │
//     │     0  1  2  S  F          │
//     └──────────────────────────────┘
//
//     fast=5: nums[5]=3, nums[slow-2]=nums[2]=2
//     不同！保留
//
//     结果: [1, 1, 2, 2, 3], 返回长度 5
//
// 关键判断：
// 如果 nums[fast] != nums[slow - 2]，说明可以保留
// 因为 slow-2 的位置是保留的第二个相同元素
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
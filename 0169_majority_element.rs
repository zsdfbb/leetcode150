// LeetCode 169. 多数元素 (Majority Element)
//
// 题目描述：
// 给定一个大小为 n 的数组 nums，返回其中的多数元素。
// 多数元素是指在数组中出现次数大于 ⌊n/2⌋ 的元素。
// 你可以假设数组是非空的，且给定的数组总是存在多数元素。
//
// 示例：
// 输入：nums = [2,2,1,1,1,2,2]
// 输出：2

struct Solution;

impl Solution {
    pub fn majority_element(nums: Vec<i32>) -> i32 {
        // 摩尔投票法: 不同的元素互相抵消
        let mut candidate: i32 = nums[0];
        let mut count = 0i32;

        for &num in &nums {
            if count == 0 {
                candidate = num;
            }
            count += if num == candidate { 1 } else { -1 };
        }
        candidate
    }
}

fn main() {
    assert_eq!(Solution::majority_element(vec![2, 2, 1, 1, 1, 2, 2]), 2);
    println!("✓ 测试1通过: [2,2,1,1,1,2,2] -> 2");

    assert_eq!(Solution::majority_element(vec![3, 2, 3]), 3);
    println!("✓ 测试2通过: [3,2,3] -> 3");

    assert_eq!(Solution::majority_element(vec![1]), 1);
    println!("✓ 测试3通过: [1] -> 1");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 摩尔投票法 - 不同的元素互相抵消，最后剩下的就是多数元素。
//
// 图示：
//
//     nums = [2, 2, 1, 1, 1, 2, 2]
//
//     步骤1: candidate=2, count=1
//     ┌──────────────────────────────┐
//     │  2  2  1  1  1  2  2       │
//     │  ^                          │
//     │  candidate=2, count=1       │
//     └──────────────────────────────┘
//
//     步骤2: num=2 == candidate
//     ┌──────────────────────────────┐
//     │  2  2  1  1  1  2  2       │
//     │     ^                       │
//     │  candidate=2, count=2       │
//     └──────────────────────────────┘
//
//     步骤3: num=1 != candidate
//     ┌──────────────────────────────┐
//     │  2  2  1  1  1  2  2       │
//     │        ^                    │
//     │  candidate=2, count=1       │
//     └──────────────────────────────┘
//
//     步骤4: num=1 != candidate
//     ┌──────────────────────────────┐
//     │  2  2  1  1  1  2  2       │
//     │           ^                 │
//     │  candidate=2, count=0       │
//     └──────────────────────────────┘
//
//     步骤5: count=0, 重新选择 candidate=1
//     ┌──────────────────────────────┐
//     │  2  2  1  1  1  2  2       │
//     │              ^              │
//     │  candidate=1, count=1       │
//     └──────────────────────────────┘
//
//     步骤6-7: 继续投票...
//
//     最终: candidate=2 (多数元素)
//
//     原理：
//     - 多数元素出现次数 > n/2
//     - 即使与其他所有元素抵消，它仍然会剩余
//     - 所以最后剩下的 candidate 一定是多数元素
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
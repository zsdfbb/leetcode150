// LeetCode 46. 全排列 (Permutations)
//
// 题目描述：
// 给定一个不含重复数字的数组 nums，返回其所有可能的全排列。可以按任意顺序返回。
//
// 示例：
// 输入：nums = [1,2,3]
// 输出：[[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]

struct Solution;

impl Solution {
    pub fn permute(nums: Vec<i32>) -> Vec<Vec<i32>> {
        let mut result = Vec::new();
        let mut path = Vec::new();
        let mut used = vec![false; nums.len()];

        fn backtrack(nums: &[i32], used: &mut Vec<bool>, path: &mut Vec<i32>, result: &mut Vec<Vec<i32>>) {
            if path.len() == nums.len() {
                result.push(path.clone());
                return;
            }

            for i in 0..nums.len() {
                if used[i] {
                    continue;
                }
                used[i] = true;
                path.push(nums[i]);
                backtrack(nums, used, path, result);
                path.pop();
                used[i] = false;
            }
        }

        backtrack(&nums, &mut used, &mut path, &mut result);
        result
    }
}

fn main() {
    let result = Solution::permute(vec![1, 2, 3]);
    assert_eq!(result.len(), 6);
    assert!(result.contains(&vec![1, 2, 3]));
    println!("✓ 测试1通过");

    let result = Solution::permute(vec![0, 1]);
    assert_eq!(result.len(), 2);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 回溯法。每次从剩余元素中选择一个加入路径。
//
// 图示：
//
//     nums = [1, 2, 3]
//
//     ┌─────────────────────────────────────────┐
//     │  回溯树:                               │
//     │                                          │
//     │           []                            │
//     │         / | \                           │
//     │        1  2  3                          │
//     │       /|\ /|\ /|\                      │
//     │      23 13 12                          │
//     │      |   |   |                         │
//     │     [123][132][213]...                 │
//     │                                          │
//     │  共 3! = 6 种排列                      │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n! × n)
// 空间复杂度：O(n)
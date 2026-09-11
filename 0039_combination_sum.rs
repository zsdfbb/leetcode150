// LeetCode 39. 组合总和 (Combination Sum)
//
// 题目描述：
// 给你一个无重复元素的数组 candidates 和一个目标数 target，找出可以使数组中数字和为 target 的所有组合。
// 同一个数字可以无限制重复被选取。
//
// 示例：
// 输入：candidates = [2,3,6,7], target = 7
// 输出：[[2,2,3],[7]]

struct Solution;

impl Solution {
    pub fn combination_sum(candidates: Vec<i32>, target: i32) -> Vec<Vec<i32>> {
        let mut result = Vec::new();
        let mut path = Vec::new();

        fn backtrack(
            candidates: &[i32],
            target: i32,
            start: usize,
            path: &mut Vec<i32>,
            result: &mut Vec<Vec<i32>>,
        ) {
            if target == 0 {
                result.push(path.clone());
                return;
            }
            if target < 0 {
                return;
            }
            for i in start..candidates.len() {
                path.push(candidates[i]);
                backtrack(candidates, target - candidates[i], i, path, result);
                path.pop();
            }
        }

        backtrack(&candidates, target, 0, &mut path, &mut result);
        result
    }
}

fn main() {
    let mut r = Solution::combination_sum(vec![2, 3, 6, 7], 7);
    for g in r.iter_mut() {
        g.sort();
    }
    r.sort();
    assert_eq!(r, vec![vec![2, 2, 3], vec![7]]);
    println!("✓ 测试1通过");

    let r = Solution::combination_sum(vec![2, 3, 5], 8);
    assert_eq!(r.len(), 3);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 回溯法。每个数字可以重复使用，所以递归时从当前位置开始。
//
// 图示：
//
//     candidates = [2, 3, 6, 7], target = 7
//
//     ┌─────────────────────────────────────────┐
//     │  回溯树:                               │
//     │                                          │
//     │          []                             │
//     │         / |  \  \                       │
//     │       2   3   6   7  → 找到 [7]        │
//     │      /    |                               │
//     │    2,2   3,3                             │
//     │    /     (6>7,跳过)                     │
//     │  2,2,2                                   │
//     │   (6<7,继续)                            │
//     │  2,2,2,2 (8>7,回溯)                    │
//     │  2,2,3 → 7 ✓ 找到 [2,2,3]             │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(target^(n/min(candidates)))
// 空间复杂度：O(target/min(candidates))
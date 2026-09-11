// LeetCode 77. 组合 (Combinations)
//
// 题目描述：
// 给定两个整数 n 和 k，返回范围 [1, n] 中所有可能的 k 个数的组合。
// 你可以按任何顺序返回答案。
//
// 示例：
// 输入：n = 4, k = 2
// 输出：[[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]
//
// 输入：n = 1, k = 1
// 输出：[[1]]

struct Solution;

impl Solution {
    pub fn combine(n: i32, k: i32) -> Vec<Vec<i32>> {
        let mut result = Vec::new();
        let mut path = Vec::new();

        fn backtrack(start: i32, n: i32, k: usize, path: &mut Vec<i32>, result: &mut Vec<Vec<i32>>) {
            if path.len() == k {
                result.push(path.clone());
                return;
            }
            // 剪枝：剩余可选元素 (n - start + 1) < 还需要 (k - len(path)) 直接返回
            if n - start + 1 < (k - path.len()) as i32 {
                return;
            }
            for i in start..=n {
                path.push(i);
                backtrack(i + 1, n, k, path, result);
                path.pop();
            }
        }

        backtrack(1, n, k as usize, &mut path, &mut result);
        result
    }
}

fn main() {
    let mut out1 = Solution::combine(4, 2);
    out1.sort();
    assert_eq!(out1, vec![vec![1, 2], vec![1, 3], vec![1, 4], vec![2, 3], vec![2, 4], vec![3, 4]]);
    println!("✓ 测试1通过: n=4, k=2 共6组");

    assert_eq!(Solution::combine(1, 1), vec![vec![1]]);
    println!("✓ 测试2通过: n=1, k=1");

    assert_eq!(Solution::combine(5, 3).len(), 10); // C(5,3) = 10
    println!("✓ 测试3通过: n=5, k=3 共10组");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 回溯。维护一个递增路径 path，从 start 开始枚举数字加入 path，再递归到 i+1。
// 当 path 长度达到 k 时收集一份答案。
//
// 剪枝：
// 若剩余可选数 (n - start + 1) 不足以填满 path 到 k 个，提早返回，避免无谓递归。
//
// 图示：
//
//     n = 4, k = 2
//
//     回溯树：
//
//               ┌── [1] ──┬── [1,2] ★
//               │        ├── [1,3] ★
//               │        └── [1,4] ★
//     start=1 ──┤
//               ├── [2] ──┬── [2,3] ★
//               │        └── [2,4] ★
//               └── [3] ──└── [3,4] ★
//
//     ★ 表示 len(path)==k，收集答案
//
//     剪枝示意 (n=5, k=3, 当前 path=[4], start=4):
//     ┌──────────────────────────────────────┐
//     │  path 长度 = 1, 还需 k - len = 2   │
//     │  剩余可选 = n - start + 1 = 2       │
//     │  2 < 2 ? 否, 仍尝试                │
//     │                                      │
//     │  若 start=5: 剩余=1, 1 < 2 → 剪枝  │
//     └──────────────────────────────────────┘
//
// 时间复杂度：O(C(n, k) × k) — 组合数 × 每组长度
// 空间复杂度：O(k) — 递归栈 + 单条 path（不计输出）
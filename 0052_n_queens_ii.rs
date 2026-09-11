// LeetCode 52. N皇后 II (N-Queens II)
//
// 题目描述：
// n 皇后问题研究的是如何将 n 个皇后放置在 n×n 的棋盘上，并且使皇后彼此之间不能相互攻击。
// 给你一个整数 n ，返回 n 皇后问题不同解决方案的数量。
//
// 示例：
// 输入：n = 4
// 输出：2
// 解释：存在两种不同的解法。
//
// 输入：n = 1
// 输出：1

struct Solution;

impl Solution {
    pub fn total_n_queens(n: i32) -> i32 {
        let n = n as usize;
        let mut cols = vec![false; n];
        let mut diag1 = vec![false; 2 * n - 1]; // 主对角线 r - c + (n - 1)
        let mut diag2 = vec![false; 2 * n - 1]; // 副对角线 r + c
        let mut count = 0;

        fn backtrack(
            row: usize,
            n: usize,
            cols: &mut Vec<bool>,
            diag1: &mut Vec<bool>,
            diag2: &mut Vec<bool>,
            count: &mut i32,
        ) {
            if row == n {
                *count += 1;
                return;
            }
            for c in 0..n {
                if cols[c] || diag1[row + n - 1 - c] || diag2[row + c] {
                    continue;
                }
                cols[c] = true;
                diag1[row + n - 1 - c] = true;
                diag2[row + c] = true;
                backtrack(row + 1, n, cols, diag1, diag2, count);
                cols[c] = false;
                diag1[row + n - 1 - c] = false;
                diag2[row + c] = false;
            }
        }

        backtrack(0, n, &mut cols, &mut diag1, &mut diag2, &mut count);
        count
    }
}

fn main() {
    assert_eq!(Solution::total_n_queens(1), 1);
    println!("✓ 测试1通过: n=1, 1种解");

    assert_eq!(Solution::total_n_queens(4), 2);
    println!("✓ 测试2通过: n=4, 2种解");

    assert_eq!(Solution::total_n_queens(5), 10);
    println!("✓ 测试3通过: n=5, 10种解");

    assert_eq!(Solution::total_n_queens(8), 92);
    println!("✓ 测试4通过: n=8, 92种解");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 逐行放置皇后。每一行尝试每一列，若当前位置与已放置的皇后不冲突（不同列、不同主对角线、不同副对角线），则放置并递归到下一行。
// 不需要显式棋盘；只用三个数组追踪已占用位置，到第 n 行计数 +1。
//
// 图示：
//
//     n = 4 的两种解法：
//
//     解法1:                解法2:
//     ┌───┬───┬───┬───┐   ┌───┬───┬───┬───┐
//     │   │   │ Q │   │   │ Q │   │   │   │
//     ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
//     │ Q │   │   │   │   │   │   │   │ Q │
//     ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
//     │   │   │   │ Q │   │   │   │ Q │   │
//     ├───┼───┼───┼───┤   ├───┼───┼───┼───┤
//     │   │ Q │   │   │   │   │ Q │   │   │
//     └───┴───┴───┴───┘   └───┴───┴───┴───┘
//
//     三种冲突示意（已放置皇后 Q）：
//
//     ┌──────────────────────────────────────┐
//     │       列冲突:  (r, c) 同列 → c 相等 │
//     │                                      │
//     │       主对角线: r - c 相等           │
//     │         Q . . .                      │
//     │         . Q . .     ← r-c 都是 0    │
//     │         . . Q .                      │
//     │                                      │
//     │       副对角线: r + c 相等           │
//     │         . . . Q                      │
//     │         . . Q .     ← r+c 都是 3    │
//     │         . Q . .                      │
//     └──────────────────────────────────────┘
//
//     回溯过程（n=4）:
//     ┌──────────────────────────────────────┐
//     │  row=0: 尝试 col=0                   │
//     │   row=1: 尝试 col=2                  │
//     │    row=2: 尝试 col=... (冲突，回溯)   │
//     │   ...                                │
//     │  到达 row=4 时计数 +1               │
//     └──────────────────────────────────────┘
//
// 时间复杂度：O(n!) — 上界，因剪枝实际更小
// 空间复杂度：O(n) — 递归栈 + 三个集合
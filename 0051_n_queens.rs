// LeetCode 51. N 皇后 (N-Queens)
//
// 题目描述：
// 按照国际象棋的规则，皇后可以攻击与之处在同一行或同一列或同一斜线上的棋子。
// n 皇后问题研究的是如何将 n 个皇后放置在 n×n 的棋盘上，并且使皇后彼此之间不能相互攻击。
// 给定一个整数 n，返回所有不同的解决方案。
//
// 示例：
// 输入：n = 4
// 输出：[[".Q..","...Q","Q...","..Q."],["..Q.","Q...","...Q",".Q.."]]

struct Solution;

impl Solution {
    pub fn solve_n_queens(n: i32) -> Vec<Vec<String>> {
        let n = n as usize;
        let mut result = Vec::new();
        let mut board = vec![vec!['.'; n]; n];
        let mut cols = vec![false; n];
        let mut diag1 = vec![false; 2 * n - 1]; // 主对角线 r - c + (n - 1)
        let mut diag2 = vec![false; 2 * n - 1]; // 副对角线 r + c

        fn backtrack(
            row: usize,
            n: usize,
            board: &mut Vec<Vec<char>>,
            cols: &mut Vec<bool>,
            diag1: &mut Vec<bool>,
            diag2: &mut Vec<bool>,
            result: &mut Vec<Vec<String>>,
        ) {
            if row == n {
                result.push(board.iter().map(|r| r.iter().collect()).collect());
                return;
            }
            for col in 0..n {
                if cols[col] || diag1[row + n - 1 - col] || diag2[row + col] {
                    continue;
                }
                board[row][col] = 'Q';
                cols[col] = true;
                diag1[row + n - 1 - col] = true;
                diag2[row + col] = true;
                backtrack(row + 1, n, board, cols, diag1, diag2, result);
                board[row][col] = '.';
                cols[col] = false;
                diag1[row + n - 1 - col] = false;
                diag2[row + col] = false;
            }
        }

        backtrack(0, n, &mut board, &mut cols, &mut diag1, &mut diag2, &mut result);
        result
    }
}

fn main() {
    let result = Solution::solve_n_queens(4);
    assert_eq!(result.len(), 2);
    println!("✓ 测试1通过: n=4, 2种解");

    let result = Solution::solve_n_queens(1);
    assert_eq!(result.len(), 1);
    println!("✓ 测试2通过: n=1, 1种解");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 回溯法，用集合记录已占用的列和对角线。
// （本实现显式维护棋盘 board 与 cols/diag1/diag2 三个标记数组，
// 与 .py 用三个 set 记录占用位置的方式等价。）
//
// 时间复杂度：O(n!) — 上界，因剪枝实际更小
// 空间复杂度：O(n) — 递归栈 + 三个标记数组
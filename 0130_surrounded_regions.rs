// LeetCode 130. 被围绕的区域 (Surrounded Regions)
//
// 题目描述：
// 给你一个 m x n 的矩阵 board，由字符 'X' 和 'O' 组成。
// 找到所有被 'X' 围绕的区域，并将这些区域里所有的 'O' 用 'X' 填充。
//
// 示例：
// 输入：board = [["X","X","X","X"],["X","O","O","X"],["X","X","O","X"],["X","O","X","X"]]
// 输出：[["X","X","X","X"],["X","X","X","X"],["X","X","X","X"],["X","O","X","X"]]

use std::collections::VecDeque;

struct Solution;

impl Solution {
    pub fn solve(board: &mut Vec<Vec<char>>) {
        if board.is_empty() || board[0].is_empty() {
            return;
        }
        let rows = board.len();
        let cols = board[0].len();

        fn flood(board: &mut Vec<Vec<char>>, q: &mut VecDeque<(usize, usize)>, r0: usize, c0: usize) {
            let rows = board.len();
            let cols = board[0].len();
            if board[r0][c0] != 'O' {
                return;
            }
            board[r0][c0] = 'E';
            q.push_back((r0, c0));
            while let Some((r, c)) = q.pop_front() {
                for (dr, dc) in [(0i32, 1i32), (0, -1), (1, 0), (-1, 0)] {
                    let nr = r as i32 + dr;
                    let nc = c as i32 + dc;
                    if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                        let (nr, nc) = (nr as usize, nc as usize);
                        if board[nr][nc] == 'O' {
                            board[nr][nc] = 'E';
                            q.push_back((nr, nc));
                        }
                    }
                }
            }
        }

        let mut q: VecDeque<(usize, usize)> = VecDeque::new();
        for i in 0..rows {
            flood(board, &mut q, i, 0);
            flood(board, &mut q, i, cols - 1);
        }
        for j in 0..cols {
            flood(board, &mut q, 0, j);
            flood(board, &mut q, rows - 1, j);
        }

        for i in 0..rows {
            for j in 0..cols {
                if board[i][j] == 'O' {
                    board[i][j] = 'X';
                } else if board[i][j] == 'E' {
                    board[i][j] = 'O';
                }
            }
        }
    }
}

fn main() {
    let mut board = vec![
        vec!['X', 'X', 'X', 'X'],
        vec!['X', 'O', 'O', 'X'],
        vec!['X', 'X', 'O', 'X'],
        vec!['X', 'O', 'X', 'X'],
    ];
    Solution::solve(&mut board);
    let expected = vec![
        vec!['X', 'X', 'X', 'X'],
        vec!['X', 'X', 'X', 'X'],
        vec!['X', 'X', 'X', 'X'],
        vec!['X', 'O', 'X', 'X'],
    ];
    assert_eq!(board, expected);
    println!("✓ 测试1通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 从边界开始 BFS，将未被围绕的 'O' 标记为 'E'，最后 'O' 变 'X'，'E' 变 'O'。
//
// 核心思想：
// 直接找被包围的区域较麻烦。反向思考：与边界相连的 'O' 一定不会被 'X' 包围，
// 因此只需从四条边界上所有 'O' 出发做 BFS，把能到达的 'O' 全部标记为 'E'（保留）。
// 剩下的 'O' 就是被完全包围的，全部填成 'X'。
//
// 图示：
//
//     board 初始:         处理边界 BFS 后:       结果:
//     X X X X            X X X X               X X X X
//     X O O X            X E E X               X X X X
//     X X O X            X X E X               X X X X
//     X O X X            X E X X               X O X X
//                         ↑ 从边界 O 出发
//                         标记到的都保留
//
//     ┌─────────────────────────────────────────┐
//     │  第1步: 从边界 'O' 出发 BFS 标记 'E'   │
//     │  第2步: 'O' → 'X'（被包围）            │
//     │          'E' → 'O'（还原，未被包围）    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(m × n)
// 空间复杂度：O(m × n)（BFS 队列）
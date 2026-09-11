// LeetCode 79. 单词搜索 (Word Search)
//
// 题目描述：
// 给定一个 m x n 二维字符网格 board 和一个字符串 word。
// 如果 word 存在于网格中，返回 true；否则返回 false。
//
// 示例：
// 输入：board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]], word = "ABCCED"
// 输出：true

struct Solution;

impl Solution {
    pub fn exist(mut board: Vec<Vec<char>>, word: String) -> bool {
        let rows = board.len();
        let cols = board[0].len();
        let bytes = word.as_bytes();

        fn dfs(
            board: &mut Vec<Vec<char>>,
            rows: usize,
            cols: usize,
            r: usize,
            c: usize,
            bytes: &[u8],
            idx: usize,
        ) -> bool {
            if idx == bytes.len() {
                return true;
            }
            if r >= rows || c >= cols || board[r][c] != bytes[idx] as char {
                return false;
            }

            let temp = board[r][c];
            board[r][c] = '#'; // 标记已访问
            let found = (if r > 0 { dfs(board, rows, cols, r - 1, c, bytes, idx + 1) } else { false })
                || (if r + 1 < rows { dfs(board, rows, cols, r + 1, c, bytes, idx + 1) } else { false })
                || (if c > 0 { dfs(board, rows, cols, r, c - 1, bytes, idx + 1) } else { false })
                || (if c + 1 < cols { dfs(board, rows, cols, r, c + 1, bytes, idx + 1) } else { false });
            board[r][c] = temp; // 回溯恢复
            found
        }

        for r in 0..rows {
            for c in 0..cols {
                if dfs(&mut board, rows, cols, r, c, bytes, 0) {
                    return true;
                }
            }
        }
        false
    }
}

fn main() {
    let board = || {
        vec![
            vec!['A', 'B', 'C', 'E'],
            vec!['S', 'F', 'C', 'S'],
            vec!['A', 'D', 'E', 'E'],
        ]
    };

    assert_eq!(Solution::exist(board(), "ABCCED".to_string()), true);
    println!("✓ 测试1通过");

    assert_eq!(Solution::exist(board(), "SEE".to_string()), true);
    println!("✓ 测试2通过");

    assert_eq!(Solution::exist(board(), "ABCB".to_string()), false);
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// DFS+回溯，标记已访问单元格，尝试四个方向。
//
// 这道题在网格上做深度优先搜索：
// 1. 枚举每个单元格作为起点；
// 2. 从起点向上下左右四个方向递归匹配 word 的下一个字符；
// 3. 访问过的单元格临时标记为 '#'，递归返回后恢复（回溯）。
//
// 时间复杂度：O(m × n × 3^L)，L 为 word 长度（四个方向中有一个是回头路）
// 空间复杂度：O(L)，递归栈深度
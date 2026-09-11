// LeetCode 200. 岛屿数量 (Number of Islands)
//
// 题目描述：
// 给你一个由 '1'（陆地）和 '0'（水）组成的二维网格，请你计算网格中岛屿的数量。
// 岛屿总是被水包围，并且每座岛屿只能由水平方向和/或垂直方向上相邻的陆地连接形成。
//
// 示例：
// 输入：grid = [["1","1","1","1","0"],["1","1","0","1","0"],["1","1","0","0","0"],["0","0","0","0","0"]]
// 输出：1

struct Solution;

impl Solution {
    pub fn num_islands(mut grid: Vec<Vec<char>>) -> i32 {
        let rows = grid.len();
        if rows == 0 {
            return 0;
        }
        let cols = grid[0].len();

        fn dfs(g: &mut Vec<Vec<char>>, r: i32, c: i32, rows: i32, cols: i32) {
            if r < 0 || r >= rows || c < 0 || c >= cols || g[r as usize][c as usize] != '1' {
                return;
            }
            g[r as usize][c as usize] = '0';
            dfs(g, r + 1, c, rows, cols);
            dfs(g, r - 1, c, rows, cols);
            dfs(g, r, c + 1, rows, cols);
            dfs(g, r, c - 1, rows, cols);
        }

        let mut count = 0;
        for i in 0..rows as i32 {
            for j in 0..cols as i32 {
                if grid[i as usize][j as usize] == '1' {
                    count += 1;
                    dfs(&mut grid, i, j, rows as i32, cols as i32);
                }
            }
        }
        count
    }
}

fn main() {
    let grid1 = vec![
        vec!['1', '1', '1', '1', '0'],
        vec!['1', '1', '0', '1', '0'],
        vec!['1', '1', '0', '0', '0'],
        vec!['0', '0', '0', '0', '0'],
    ];
    assert_eq!(Solution::num_islands(grid1), 1);
    println!("✓ 测试1通过");

    let grid2 = vec![
        vec!['1', '1', '0', '0', '0'],
        vec!['1', '1', '0', '0', '0'],
        vec!['0', '0', '1', '0', '0'],
        vec!['0', '0', '0', '1', '1'],
    ];
    assert_eq!(Solution::num_islands(grid2), 3);
    println!("✓ 测试2通过");

    // 空网格边界
    assert_eq!(Solution::num_islands(Vec::new()), 0);
    println!("✓ 测试3通过: 空网格 = 0");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 遍历网格，遇到'1'时DFS将整个岛屿淹没，计数+1。
//
// 图示：
//
//     grid = [["1","1","0","0","0"],
//             ["1","1","0","0","0"],
//             ["0","0","1","0","0"],
//             ["0","0","0","1","1"]]
//
//     ┌─────────────────────────────────────────┐
//     │  1 1 0 0 0    遍历到(0,0)='1'        │
//     │  1 1 0 0 0    → DFS淹没整个岛屿      │
//     │  0 0 1 0 0    → count = 1             │
//     │  0 0 0 1 1                              │
//     │                                          │
//     │  继续遍历到(2,2)='1'                  │
//     │  → DFS淹没 → count = 2                │
//     │                                          │
//     │  遍历到(3,3)='1'                      │
//     │  → DFS淹没 → count = 3                │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(m × n)
// 空间复杂度：O(m × n) 最坏情况
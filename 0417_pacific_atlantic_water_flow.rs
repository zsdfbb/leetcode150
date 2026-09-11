// LeetCode 417. 太平洋大西洋水流问题 (Pacific Atlantic Water Flow)
//
// 题目描述：
// 有一个 m×n 的矩形岛屿与太平洋和大西洋相邻。雨水可以从岛屿边界流入海洋。
// 返回矩阵中那些既能流到太平洋又能流到大西洋的单元格的坐标。
//
// 示例：
// 输入：heights = [[1,2,2,3,5],[3,2,3,4,4],[2,4,5,3,1],[6,7,1,4,5],[5,1,1,2,4]]
// 输出：[[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]

use std::collections::VecDeque;

// 从给定起点集合反向 BFS：只有 heights[nr][nc] >= heights[r][c] 才可继续
fn flood(heights: &[Vec<i32>], starts: &[(usize, usize)]) -> Vec<Vec<bool>> {
    let (rows, cols) = (heights.len(), heights[0].len());
    let dirs = [(-1i32, 0i32), (1, 0), (0, -1), (0, 1)];
    let mut seen = vec![vec![false; cols]; rows];
    let mut queue = VecDeque::new();

    for &(r, c) in starts {
        seen[r][c] = true;
        queue.push_back((r, c));
    }

    while let Some((r, c)) = queue.pop_front() {
        let h = heights[r][c];
        for (dr, dc) in dirs {
            let nr = r as i32 + dr;
            let nc = c as i32 + dc;
            if nr >= 0 && nc >= 0 && (nr as usize) < rows && (nc as usize) < cols {
                let (nr, nc) = (nr as usize, nc as usize);
                if !seen[nr][nc] && heights[nr][nc] >= h {
                    seen[nr][nc] = true;
                    queue.push_back((nr, nc));
                }
            }
        }
    }
    seen
}

struct Solution;

impl Solution {
    pub fn pacific_atlantic(heights: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let rows = heights.len();
        if rows == 0 {
            return Vec::new();
        }
        let cols = heights[0].len();

        // 太平洋边界：上边 + 左边
        let mut pac_starts = Vec::new();
        for i in 0..rows {
            pac_starts.push((i, 0));
        }
        for j in 0..cols {
            pac_starts.push((0, j));
        }
        let pac = flood(&heights, &pac_starts);

        // 大西洋边界：下边 + 右边
        let mut atl_starts = Vec::new();
        for i in 0..rows {
            atl_starts.push((i, cols - 1));
        }
        for j in 0..cols {
            atl_starts.push((rows - 1, j));
        }
        let atl = flood(&heights, &atl_starts);

        // 取交集
        let mut res = Vec::new();
        for r in 0..rows {
            for c in 0..cols {
                if pac[r][c] && atl[r][c] {
                    res.push(vec![r as i32, c as i32]);
                }
            }
        }
        res
    }
}

fn main() {
    let heights = vec![
        vec![1, 2, 2, 3, 5],
        vec![3, 2, 3, 4, 4],
        vec![2, 4, 5, 3, 1],
        vec![6, 7, 1, 4, 5],
        vec![5, 1, 1, 2, 4],
    ];
    let r = Solution::pacific_atlantic(heights);
    let expect = vec![vec![0, 4], vec![1, 3], vec![1, 4], vec![2, 2], vec![3, 0], vec![3, 1], vec![4, 0]];
    assert_eq!(r.len(), 7);
    for e in &expect {
        assert!(r.contains(e));
    }
    println!("✓ 测试通过!");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 从边界反向BFS，太平洋边界和大西洋边界分别扩展，取交集。
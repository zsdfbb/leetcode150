// LeetCode 63. 不同路径 II (Unique Paths II)
//
// 题目描述：
// 一个机器人位于 m x n 网格的左上角，每次只能向下或向右移动一步。
// 网格中有些位置有障碍物，不能通过。计算从左上角到右下角有多少条不同路径。
//
// 示例：
// 输入：obstacleGrid = [[0,0,0],[0,1,0],[0,0,0]]
// 输出：2

struct Solution;

impl Solution {
    pub fn unique_paths_with_obstacles(obstacle_grid: Vec<Vec<i32>>) -> i32 {
        let m = obstacle_grid.len();
        let n = obstacle_grid[0].len();

        if obstacle_grid[0][0] == 1 || obstacle_grid[m - 1][n - 1] == 1 {
            return 0;
        }

        let mut dp = vec![0i64; n];
        dp[0] = 1;

        for i in 0..m {
            for j in 0..n {
                if obstacle_grid[i][j] == 1 {
                    dp[j] = 0;
                } else if j > 0 {
                    dp[j] += dp[j - 1];
                }
            }
        }

        dp[n - 1] as i32
    }
}

fn main() {
    assert_eq!(
        Solution::unique_paths_with_obstacles(vec![vec![0, 0, 0], vec![0, 1, 0], vec![0, 0, 0]]),
        2
    );
    println!("✓ 测试1通过");

    assert_eq!(
        Solution::unique_paths_with_obstacles(vec![vec![0, 1], vec![0, 0]]),
        1
    );
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 在不同路径I的基础上，遇到障碍物时路径数设为0。
//
// 图示：
//
//     obstacleGrid = [[0, 0, 0],
//                     [0, 1, 0],
//                     [0, 0, 0]]
//
//     ┌─────────────────────────────────────────┐
//     │  1   1   1    ← 第一行                 │
//     │                                          │
//     │  1   0   1    ← 第二行中间有障碍       │
//     │                                          │
//     │  1   1   2    ← 第三行                 │
//     │                                          │
//     │  结果 = 2                               │
//     └─────────────────────────────────────────┘
//
//     路径1: 右→右→下→下
//     路径2: 下→下→右→右
//
//     注意：障碍物位置 dp 值为0，不影响其他位置
//
// 时间复杂度：O(m × n)
// 空间复杂度：O(n)
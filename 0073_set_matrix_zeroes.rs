// LeetCode 73. 矩阵置零 (Set Matrix Zeroes)
//
// 题目描述：
// 给定一个 m x n 的矩阵，如果一个元素为 0，则将其所在行和列的所有元素都设为 0。请使用原地算法。
//
// 示例：
// 输入：matrix = [[1,1,1],[1,0,1],[1,1,1]]
// 输出：[[1,0,1],[0,0,0],[1,0,1]]

struct Solution;

impl Solution {
    pub fn set_zeroes(matrix: &mut Vec<Vec<i32>>) {
        let rows = matrix.len();
        let cols = matrix[0].len();
        let mut first_row_zero = false;
        let mut first_col_zero = false;

        for i in 0..rows {
            if matrix[i][0] == 0 {
                first_col_zero = true;
            }
        }
        for j in 0..cols {
            if matrix[0][j] == 0 {
                first_row_zero = true;
            }
        }

        for i in 1..rows {
            for j in 1..cols {
                if matrix[i][j] == 0 {
                    matrix[i][0] = 0;
                    matrix[0][j] = 0;
                }
            }
        }

        for i in 1..rows {
            for j in 1..cols {
                if matrix[i][0] == 0 || matrix[0][j] == 0 {
                    matrix[i][j] = 0;
                }
            }
        }

        if first_row_zero {
            for j in 0..cols {
                matrix[0][j] = 0;
            }
        }
        if first_col_zero {
            for i in 0..rows {
                matrix[i][0] = 0;
            }
        }
    }
}

fn main() {
    let mut m1 = vec![vec![1, 1, 1], vec![1, 0, 1], vec![1, 1, 1]];
    Solution::set_zeroes(&mut m1);
    assert_eq!(m1, vec![vec![1, 0, 1], vec![0, 0, 0], vec![1, 0, 1]]);
    println!("✓ 测试1通过");

    let mut m2 = vec![vec![0, 1, 2, 0], vec![3, 4, 5, 2], vec![1, 3, 1, 5]];
    Solution::set_zeroes(&mut m2);
    assert_eq!(m2, vec![vec![0, 0, 0, 0], vec![0, 4, 5, 0], vec![0, 3, 1, 0]]);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 用第一行和第一列作为标记，记录哪些行和列需要置零。
//
// 图示：
//
//     matrix = [[1, 1, 1],
//               [1, 0, 1],
//               [1, 1, 1]]
//
//     ┌─────────────────────────────────────────┐
//     │  第1步: 检查第一行/列是否有0          │
//     │  第一行: 无0, first_row_zero=False     │
//     │  第一列: 无0, first_col_zero=False     │
//     │                                          │
//     │  第2步: 用第一行/列标记                │
//     │  matrix[1][1]=0 → 标记行1列1          │
//     │  matrix[1][0]=0, matrix[0][1]=0        │
//     │                                          │
//     │  第3步: 根据标记置零                   │
//     │  matrix[1][1]=0 (原位置)              │
//     │  matrix[1][0]=0, matrix[0][1]=0        │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(m × n)
// 空间复杂度：O(1)
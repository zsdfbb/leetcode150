// LeetCode 48. 旋转图像 (Rotate Image)
//
// 题目描述：
// 给定一个 n × n 的二维矩阵 matrix 表示一个图像。请你将图像顺时针旋转 90 度。
// 你必须在 原地 旋转图像，不能使用另一个矩阵。
//
// 示例：
// 输入：matrix = [[1,2,3],[4,5,6],[7,8,9]]
// 输出：[[7,4,1],[8,5,2],[9,6,3]]

struct Solution;

impl Solution {
    pub fn rotate(matrix: &mut Vec<Vec<i32>>) {
        let n = matrix.len();

        for i in 0..n {
            for j in (i + 1)..n {
                let t = matrix[i][j];
                matrix[i][j] = matrix[j][i];
                matrix[j][i] = t;
            }
        }

        for row in matrix.iter_mut() {
            row.reverse();
        }
    }
}

fn main() {
    // 测试1
    let mut m1 = vec![vec![1, 2, 3], vec![4, 5, 6], vec![7, 8, 9]];
    Solution::rotate(&mut m1);
    assert_eq!(m1, vec![vec![7, 4, 1], vec![8, 5, 2], vec![9, 6, 3]]);
    println!("✓ 测试1通过");

    // 测试2
    let mut m2 = vec![
        vec![5, 1, 9, 11],
        vec![2, 4, 8, 10],
        vec![13, 3, 6, 7],
        vec![15, 14, 12, 16],
    ];
    Solution::rotate(&mut m2);
    assert_eq!(
        m2,
        vec![
            vec![15, 13, 2, 5],
            vec![14, 3, 4, 1],
            vec![12, 6, 8, 9],
            vec![16, 7, 10, 11],
        ]
    );
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 先沿对角线转置，再水平翻转每一行。
//
// 图示：
//
//     原始:                转置:               翻转:
//     1 2 3              1 4 7              7 4 1
//     4 5 6              2 5 8              8 5 2
//     7 8 9              3 6 9              9 6 3
//
//     ┌─────────────────────────────────────────┐
//     │  第1步: 沿对角线转置 (i,j)↔(j,i)      │
//     │  matrix[i][j], matrix[j][i] =         │
//     │      matrix[j][i], matrix[i][j]        │
//     │                                          │
//     │  第2步: 每行翻转                        │
//     │  row.reverse()                          │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n²)
// 空间复杂度：O(1)
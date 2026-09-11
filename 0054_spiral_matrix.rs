// LeetCode 54. 螺旋矩阵 (Spiral Matrix)
//
// 题目描述：
// 给你一个 m 行 n 列的矩阵 matrix，请按照顺时针螺旋顺序，返回矩阵中的所有元素。
//
// 示例：
// 输入：matrix = [[1,2,3],[4,5,6],[7,8,9]]
// 输出：[1,2,3,6,9,8,7,4,5]

struct Solution;

impl Solution {
    pub fn spiral_order(matrix: Vec<Vec<i32>>) -> Vec<i32> {
        let mut result = Vec::new();
        if matrix.is_empty() {
            return result;
        }

        let (mut top, mut bottom) = (0i32, matrix.len() as i32 - 1);
        let (mut left, mut right) = (0i32, matrix[0].len() as i32 - 1);

        while top <= bottom && left <= right {
            for i in left..=right {
                result.push(matrix[top as usize][i as usize]);
            }
            top += 1;

            for i in top..=bottom {
                result.push(matrix[i as usize][right as usize]);
            }
            right -= 1;

            if top <= bottom {
                for i in (left..=right).rev() {
                    result.push(matrix[bottom as usize][i as usize]);
                }
                bottom -= 1;
            }

            if left <= right {
                for i in (top..=bottom).rev() {
                    result.push(matrix[i as usize][left as usize]);
                }
                left += 1;
            }
        }

        result
    }
}

fn main() {
    assert_eq!(
        Solution::spiral_order(vec![vec![1, 2, 3], vec![4, 5, 6], vec![7, 8, 9]]),
        vec![1, 2, 3, 6, 9, 8, 7, 4, 5]
    );
    println!("✓ 测试1通过");

    assert_eq!(
        Solution::spiral_order(vec![
            vec![1, 2, 3, 4],
            vec![5, 6, 7, 8],
            vec![9, 10, 11, 12],
        ]),
        vec![1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7]
    );
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 模拟螺旋路径，维护上下左右四个边界。
//
// 图示：
//
//     matrix = [[1, 2, 3],
//               [4, 5, 6],
//               [7, 8, 9]]
//
//     ┌─────────────────────────────────────────┐
//     │  路径:                                  │
//     │  → 1, 2, 3                             │
//     │  ↓ 6, 9                                │
//     │  ← 8, 7                                │
//     │  ↑ 4                                   │
//     │  → 5                                   │
//     │                                          │
//     │  边界变化:                              │
//     │  top=0→1, bottom=2→1                  │
//     │  left=0→1, right=2→1                  │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(m × n)
// 空间复杂度：O(1) 不计输出
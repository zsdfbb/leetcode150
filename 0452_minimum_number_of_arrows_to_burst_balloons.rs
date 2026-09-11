// LeetCode 452. 用最少数量的箭引爆气球 (Minimum Number of Arrows to Burst Balloons)
//
// 题目描述：
// 在坐标系中有一些气球，给你一个数组 points，其中 points[i] = [x_start, x_end] 表示直径在 x_start 和 x_end 之间的气球。
// 射一支箭沿着 x 轴从某点垂直向上，可以引爆 x 坐标在直径范围内的所有气球。
// 返回引爆所有气球所需的最小箭数。
//
// 示例：
// 输入：points = [[10,16],[2,8],[1,6],[7,12]]
// 输出：2

struct Solution;

impl Solution {
    pub fn find_min_arrow_shots(points: Vec<Vec<i32>>) -> i32 {
        if points.is_empty() {
            return 0;
        }

        let mut points = points;
        points.sort_by_key(|p| p[1]);

        let mut arrows = 1;
        let mut end = points[0][1];
        for p in &points[1..] {
            if p[0] > end {
                arrows += 1;
                end = p[1];
            }
        }
        arrows
    }
}

fn main() {
    assert_eq!(
        Solution::find_min_arrow_shots(vec![vec![10, 16], vec![2, 8], vec![1, 6], vec![7, 12]]),
        2
    );
    println!("✓ 测试1通过");

    assert_eq!(
        Solution::find_min_arrow_shots(vec![vec![1, 2], vec![3, 4], vec![5, 6], vec![7, 8]]),
        4
    );
    println!("✓ 测试2通过");

    assert_eq!(
        Solution::find_min_arrow_shots(vec![vec![1, 2], vec![2, 3], vec![3, 4], vec![4, 5]]),
        2
    );
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 按结束位置排序，尽量一支箭引爆更多气球。
//
// 图示：
//
//     points = [[10,16],[2,8],[1,6],[7,12]]
//
//     按结束位置排序：[[1,6],[2,8],[7,12],[10,16]]
//
//     ┌─────────────────────────────────────────┐
//     │  第1支箭：在 x=6 处发射               │
//     │  引爆 [1,6] 和 [2,8]（有重叠）         │
//     │                                          │
//     │  [1,6]   [2,8]                         │
//     │  ──────  ──────                        │
//     │     ↑                                   │
//     │    箭                                  │
//     │                                          │
//     │  第2支箭：在 x=12 处发射               │
//     │  引爆 [7,12] 和 [10,16]（有重叠）      │
//     │                                          │
//     │        [7,12]    [10,16]               │
//     │        ──────    ──────                │
//     │              ↑                          │
//     │             箭                          │
//     └─────────────────────────────────────────┘
//
//     总共需要 2 支箭
//
// 为什么按结束位置排序？
// - 尽可能晚地射箭，可以引爆更多后续气球
// - 贪心策略
//
// 时间复杂度：O(n log n)
// 空间复杂度：O(1)
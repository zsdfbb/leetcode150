// LeetCode 149. 直线上最多的点数 (Max Points on a Line)
//
// 题目描述：
// 给你一个数组 points ，其中 points[i] = [xi, yi] 表示 X-Y 平面上的一个点。
// 求最多有多少个点位于同一条直线上。
//
// 示例：
// 输入：points = [[1,1],[2,2],[3,3]]
// 输出：3
//
// 输入：points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]
// 输出：4

use std::collections::HashMap;

struct Solution;

impl Solution {
    pub fn max_points(points: Vec<Vec<i32>>) -> i32 {
        let n = points.len();
        if n <= 2 {
            return n as i32;
        }
        let mut best = 0i32;
        for i in 0..n {
            let mut slope_count: HashMap<(i32, i32), i32> = HashMap::new();
            let mut same = 1i32; // 与 points[i] 重合的点
            for j in i + 1..n {
                let dy = points[j][1] - points[i][1];
                let dx = points[j][0] - points[i][0];
                if dy == 0 && dx == 0 {
                    same += 1;
                    continue;
                }
                let key = reduce(dy, dx);
                *slope_count.entry(key).or_insert(0) += 1;
            }
            let local = slope_count.values().copied().max().unwrap_or(0);
            best = best.max(local + same);
        }
        best
    }
}

// 把斜率约分到最简整数对; dx < 0 时整体取反统一符号
fn reduce(dy: i32, dx: i32) -> (i32, i32) {
    if dx == 0 {
        return (1, 0); // 垂直线
    }
    if dy == 0 {
        return (0, 1); // 水平线
    }
    let g = igcd(dy, dx);
    let (mut ry, mut rx) = (dy / g, dx / g);
    if rx < 0 {
        ry = -ry;
        rx = -rx;
    }
    (ry, rx)
}

fn igcd(mut a: i32, mut b: i32) -> i32 {
    if a < 0 {
        a = -a;
    }
    if b < 0 {
        b = -b;
    }
    while b != 0 {
        let t = a % b;
        a = b;
        b = t;
    }
    a
}

fn main() {
    assert_eq!(Solution::max_points(vec![vec![1, 1], vec![2, 2], vec![3, 3]]), 3);
    println!("✓ 测试1通过: 三点共线 = 3");

    assert_eq!(
        Solution::max_points(vec![
            vec![1, 1],
            vec![3, 2],
            vec![5, 3],
            vec![4, 1],
            vec![2, 3],
            vec![1, 4]
        ]),
        4
    );
    println!("✓ 测试2通过: 官方用例 = 4");

    assert_eq!(Solution::max_points(vec![vec![0, 0], vec![0, 0], vec![0, 0]]), 3);
    println!("✓ 测试3通过: 全部重合 = 3");

    assert_eq!(
        Solution::max_points(vec![vec![1, 1], vec![1, 2], vec![1, 3], vec![2, 1]]),
        3
    );
    println!("✓ 测试4通过: 垂直线 = 3");

    assert_eq!(Solution::max_points(vec![vec![0, 0]]), 1);
    println!("✓ 测试5通过: 单点 = 1");

    assert_eq!(Solution::max_points(Vec::new()), 0);
    println!("✓ 测试6通过: 空数组 = 0");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 枚举每个点 i 作为"基准点"，统计其他点与它连线的斜率，相同斜率的点一定共线。
// 斜率用约分后的 (dy, dx) 元组表示，避免浮点数精度问题。
// 最后答案 = max(某斜率计数 + 重合点数)。
//
// 斜率约分：
//     ┌─────────────────────────────────────────┐
//     │  dx = 0        → (1, 0)   垂直线       │
//     │  dy = 0        → (0, 1)   水平线       │
//     │  否则          → 约分后，dx<0 时取反    │
//     └─────────────────────────────────────────┘
//
//     用 gcd(dy, dx) 约分；dx < 0 时整体取反，确保 (1,1) 和 (-1,-1)
//     映射到同一个键。
//
// 图示（官方用例）：
//
//     ┌─────────────────────────────────────────────┐
//     │  points = [[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]]
//     │                                              │
//     │  以 (1,1) 为基准，斜率统计：                │
//     │    (3,2)-(1,1): (1,2)   → [3,2]              │
//     │    (5,3)-(1,1): (2,4)=(1,2) → [5,3]          │
//     │    (4,1)-(1,1): (0,3)=(0,1) → [4,1]          │
//     │    (2,3)-(1,1): (2,1)   → [2,3]              │
//     │    (1,4)-(1,1): (3,0)=(1,0) → [1,4]          │
//     │                                              │
//     │  相同斜率 (1,2) 出现 2 次：                  │
//     │    [1,1], [3,2], [5,3] 共线 → 3 个点        │
//     │  ...                                         │
//     │  某基准点上某斜率出现 3 次 + 基准点 = 4      │
//     └─────────────────────────────────────────────┘
//
// 时间复杂度：O(n^2)
// 空间复杂度：O(n) — 每轮的哈希表最多 O(n)
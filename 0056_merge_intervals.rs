// LeetCode 56. 合并区间 (Merge Intervals)
//
// 题目描述：
// 以数组 intervals 表示若干个区间的集合，其中单个区间为 intervals[i] = [starti, endi]。
// 请你合并所有重叠的区间，返回一个不重叠的区间数组。
//
// 示例：
// 输入：intervals = [[1,3],[2,6],[8,10],[15,18]]
// 输出：[[1,6],[8,10],[15,18]]

struct Solution;

impl Solution {
    pub fn merge(intervals: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        if intervals.is_empty() {
            return Vec::new();
        }

        let mut intervals = intervals;
        intervals.sort_by(|a, b| a[0].cmp(&b[0]));
        let mut merged: Vec<Vec<i32>> = vec![intervals[0].clone()];

        for interval in intervals.into_iter().skip(1) {
            let (start, end) = (interval[0], interval[1]);
            let last = merged.last_mut().unwrap();
            if start <= last[1] {
                last[1] = last[1].max(end);
            } else {
                merged.push(vec![start, end]);
            }
        }

        merged
    }
}

fn main() {
    assert_eq!(
        Solution::merge(vec![vec![1, 3], vec![2, 6], vec![8, 10], vec![15, 18]]),
        vec![vec![1, 6], vec![8, 10], vec![15, 18]]
    );
    println!("✓ 测试1通过");

    assert_eq!(
        Solution::merge(vec![vec![1, 4], vec![4, 5]]),
        vec![vec![1, 5]]
    );
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 按起始点排序，依次合并重叠区间。
//
// 图示：
//
//     intervals = [[1,3], [2,6], [8,10], [15,18]]
//
//     ┌─────────────────────────────────────────┐
//     │  排序后: [1,3], [2,6], [8,10], [15,18]│
//     │                                          │
//     │  [1,3] 和 [2,6]: 2<=3, 合并→[1,6]    │
//     │  [1,6] 和 [8,10]: 8>6, 不合并        │
//     │  [8,10] 和 [15,18]: 15>10, 不合并    │
//     │                                          │
//     │  结果: [[1,6], [8,10], [15,18]]       │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n log n)
// 空间复杂度：O(n)
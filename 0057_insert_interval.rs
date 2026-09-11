// LeetCode 57. 插入区间 (Insert Interval)
//
// 题目描述：
// 给你一个 无重叠 的区间列表，按起始点排序。插入一个新区间。
// 如果有必要，合并重叠的区间。
//
// 示例：
// 输入：intervals = [[1,3],[6,9]], newInterval = [2,5]
// 输出：[[1,5],[6,9]]

struct Solution;

impl Solution {
    pub fn insert(intervals: Vec<Vec<i32>>, new_interval: Vec<i32>) -> Vec<Vec<i32>> {
        let mut result = Vec::new();
        let n = intervals.len();
        let mut i = 0;

        // 阶段1: 左边不重叠的区间
        while i < n && intervals[i][1] < new_interval[0] {
            result.push(intervals[i].clone());
            i += 1;
        }

        // 阶段2: 合并重叠区间
        let mut ni = new_interval.clone();
        while i < n && intervals[i][0] <= ni[1] {
            ni[0] = ni[0].min(intervals[i][0]);
            ni[1] = ni[1].max(intervals[i][1]);
            i += 1;
        }
        result.push(ni);

        // 阶段3: 右边不重叠的区间
        while i < n {
            result.push(intervals[i].clone());
            i += 1;
        }

        result
    }
}

fn main() {
    assert_eq!(
        Solution::insert(vec![vec![1, 3], vec![6, 9]], vec![2, 5]),
        vec![vec![1, 5], vec![6, 9]]
    );
    println!("✓ 测试1通过");

    assert_eq!(
        Solution::insert(
            vec![vec![1, 2], vec![3, 5], vec![6, 7], vec![8, 10], vec![12, 16]],
            vec![4, 8]
        ),
        vec![vec![1, 2], vec![3, 10], vec![12, 16]]
    );
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 分三个阶段处理：左边不重叠、中间重叠合并、右边不重叠。
//
// 图示：
//
//     intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]]
//     newInterval = [4, 8]
//
//     ┌─────────────────────────────────────────┐
//     │  阶段1: [1,2] 的 end=2 < 4             │
//     │         直接添加到结果                  │
//     │                                          │
//     │  阶段2: [3,5] 的 start=3 <= 8           │
//     │         合并: [min(4,3), max(8,5)]      │
//     │              = [3, 8]                   │
//     │                                          │
//     │  [6,7] 的 start=6 <= 8                  │
//     │  合并: [min(3,6), max(8,7)] = [3,8]    │
//     │                                          │
//     │  [8,10] 的 start=8 <= 8                 │
//     │  合并: [min(3,8), max(8,10)] = [3,10]  │
//     │                                          │
//     │  阶段3: [12,16] 的 start=12 > 10        │
//     │         直接添加到结果                  │
//     └─────────────────────────────────────────┘
//
//     结果: [[1,2],[3,10],[12,16]]
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)（不算输出）
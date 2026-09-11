// LeetCode 506. 相对名次 (Relative Ranks)
//
// 题目描述：
// 给你一个长度为 n 的数组 sport_result，其中 sport_result[i] 是第 i 位运动员的比赛成绩。
// 根据成绩排出名次后，返回一个长度为 n 的数组，其中第 i 位元素是第 i 位运动员的名次。
// 前三名的名次分别为 "Gold Medal"、"Silver Medal" 和 "Bronze Medal"。
//
// 示例：
// 输入：sport_result = [5,4,3,2,1]
// 输出：["Gold Medal","Silver Medal","Bronze Medal","4","5"]

struct Solution;

impl Solution {
    pub fn find_relative_ranks(score: Vec<i32>) -> Vec<String> {
        let mut arr: Vec<(i32, usize)> = score.iter().enumerate().map(|(i, &v)| (v, i)).collect();
        arr.sort_by(|a, b| b.0.cmp(&a.0));

        let mut result = vec![String::new(); score.len()];
        for (rank, &(_, i)) in arr.iter().enumerate() {
            result[i] = match rank {
                0 => "Gold Medal".to_string(),
                1 => "Silver Medal".to_string(),
                2 => "Bronze Medal".to_string(),
                r => (r + 1).to_string(),
            };
        }
        result
    }
}

fn main() {
    assert_eq!(
        Solution::find_relative_ranks(vec![5, 4, 3, 2, 1]),
        vec!["Gold Medal", "Silver Medal", "Bronze Medal", "4", "5"]
    );
    println!("✓ 测试1通过");

    assert_eq!(
        Solution::find_relative_ranks(vec![10, 3, 8, 9, 4]),
        vec!["Gold Medal", "5", "Bronze Medal", "Silver Medal", "4"]
    );
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 排序后根据排名分配名次。
//
// 图示：
//
//     score = [5, 4, 3, 2, 1]
//
//     ┌─────────────────────────────────────────┐
//     │  排序后: (0,5),(1,4),(2,3),(3,2),(4,1) │
//     │                                          │
//     │  排名1 (索引0): Gold Medal             │
//     │  排名2 (索引1): Silver Medal           │
//     │  排名3 (索引2): Bronze Medal           │
//     │  排名4 (索引3): "4"                    │
//     │  排名5 (索引4): "5"                    │
//     │                                          │
//     │  结果: ["Gold Medal","Silver Medal",   │
//     │         "Bronze Medal","4","5"]         │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n log n)
// 空间复杂度：O(n)
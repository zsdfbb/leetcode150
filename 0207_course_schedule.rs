// LeetCode 207. 课程表 (Course Schedule)
//
// 题目描述：
// 你这个学期必须选修 numCourses 门课程，记为 0 到 numCourses - 1。
// 在选修某些课程之前需要一些先修课程。先修课程按数组 prerequisites 给出，
// 其中 prerequisites[i] = [ai, bi] 表示如果要学习课程 ai 则必须先学习课程 bi。
// 请判断是否可能完成所有课程的学习。如果可以，返回 true；否则返回 false。
//
// 示例：
// 输入：numCourses = 2, prerequisites = [[1,0]]
// 输出：true
// 解释：学习课程 1 之前，需要完成课程 0。这是可能的。

use std::collections::VecDeque;

struct Solution;

impl Solution {
    pub fn can_finish(num_courses: i32, prerequisites: Vec<Vec<i32>>) -> bool {
        let n = num_courses as usize;
        let mut graph = vec![Vec::new(); n];
        let mut in_degree = vec![0; n];

        for p in &prerequisites {
            let (course, prereq) = (p[0] as usize, p[1] as usize);
            graph[prereq].push(course);
            in_degree[course] += 1;
        }

        let mut queue = VecDeque::new();
        for i in 0..n {
            if in_degree[i] == 0 {
                queue.push_back(i);
            }
        }

        let mut taken = 0;
        while let Some(node) = queue.pop_front() {
            taken += 1;
            for &neighbor in &graph[node] {
                in_degree[neighbor] -= 1;
                if in_degree[neighbor] == 0 {
                    queue.push_back(neighbor);
                }
            }
        }

        taken == n
    }
}

fn main() {
    // 测试1: numCourses=2, [[1,0]] -> true
    assert_eq!(Solution::can_finish(2, vec![vec![1, 0]]), true);
    println!("✓ 测试1通过: 可以完成");

    // 测试2: numCourses=2, [[1,0],[0,1]] -> false (有环)
    assert_eq!(Solution::can_finish(2, vec![vec![1, 0], vec![0, 1]]), false);
    println!("✓ 测试2通过: 有环，不能完成");

    // 测试3: numCourses=3, [[1,0],[2,1]] -> true
    assert_eq!(Solution::can_finish(3, vec![vec![1, 0], vec![2, 1]]), true);
    println!("✓ 测试3通过: 可以完成");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 拓扑排序。如果能对所有课程进行拓扑排序，说明没有环，可以完成所有课程。
//
// 图示：
//
//     numCourses = 4
//     prerequisites = [[1,0],[2,0],[3,1],[3,2]]
//
//     图：
//     0 → 1 → 3
//     0 → 2 → 3
//
//     ┌─────────────────────────────────────────┐
//     │  拓扑排序过程：                         │
//     │                                          │
//     │  in_degree: [0, 1, 1, 2]               │
//     │  队列: [0] (in_degree=0)               │
//     │                                          │
//     │  处理 0: 移除 0→1, 0→2                 │
//     │  in_degree: [0, 0, 0, 2]               │
//     │  队列: [1, 2]                           │
//     │                                          │
//     │  处理 1: 移除 1→3                       │
//     │  in_degree: [0, 0, 0, 1]               │
//     │  队列: [2]                              │
//     │                                          │
//     │  处理 2: 移除 2→3                       │
//     │  in_degree: [0, 0, 0, 0]               │
//     │  队列: [3]                              │
//     │                                          │
//     │  处理 3:                                 │
//     │  taken = 4 = numCourses → True         │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(V + E)
// 空间复杂度：O(V + E)
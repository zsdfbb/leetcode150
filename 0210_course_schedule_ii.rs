// LeetCode 210. 课程表 II (Course Schedule II)
//
// 题目描述：
// 你这个学期必须选修 numCourses 门课程，记为 0 到 numCourses - 1。
// 在选修某些课程之前需要一些先修课程。请返回你为了学完所有课程所安排的学习顺序。
// 如果不可能完成所有课程，返回空数组。
//
// 示例：
// 输入：numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
// 输出：[0,1,2,3]

use std::collections::VecDeque;

struct Solution;

impl Solution {
    pub fn find_order(num_courses: i32, prerequisites: Vec<Vec<i32>>) -> Vec<i32> {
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

        let mut order = Vec::new();
        while let Some(node) = queue.pop_front() {
            order.push(node as i32);
            for &neighbor in &graph[node] {
                in_degree[neighbor] -= 1;
                if in_degree[neighbor] == 0 {
                    queue.push_back(neighbor);
                }
            }
        }

        if order.len() == n { order } else { Vec::new() }
    }
}

fn main() {
    // 测试1: numCourses=4, [[1,0],[2,0],[3,1],[3,2]] -> 长度4的合法顺序
    let res = Solution::find_order(4, vec![vec![1, 0], vec![2, 0], vec![3, 1], vec![3, 2]]);
    assert_eq!(res.len(), 4);
    println!("✓ 测试1通过");

    // 测试2: numCourses=1, [] -> [0]
    assert_eq!(Solution::find_order(1, Vec::new()), vec![0]);
    println!("✓ 测试2通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 拓扑排序，BFS版本。返回课程学习顺序。
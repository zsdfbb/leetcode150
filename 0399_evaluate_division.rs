// LeetCode 399. 除法求值 (Evaluate Division)
//
// 题目描述：
// 给你一个变量对数组 equations，每个变量对中，两个变量分别用字母表示。
// 再给你一个数值数组 values，其中 values[i] 表示 equations[i][0] 与 equations[i][1] 的比值。
// 最后给你一些问题 queries，根据已知信息返回结果。
//
// 示例：
// 输入：equations = [["a","b"],["b","c"]], values = [2.0,3.0],
//      queries = [["a","c"],["b","a"],["a","e"],["a","a"],["x","x"]]
// 输出：[6.00000,0.50000,-1.00000,1.00000,-1.00000]

use std::collections::{HashMap, VecDeque};

// 将变量名转为整数下标；不存在则分配新下标并同步扩展邻接表
fn node_id(name: &str, id: &mut HashMap<String, usize>, adj: &mut Vec<Vec<(usize, f64)>>) -> usize {
    if let Some(&i) = id.get(name) {
        i
    } else {
        let i = id.len();
        id.insert(name.to_string(), i);
        adj.push(Vec::new());
        i
    }
}

struct Solution;

impl Solution {
    pub fn calc_equation(
        equations: Vec<Vec<String>>,
        values: Vec<f64>,
        queries: Vec<Vec<String>>,
    ) -> Vec<f64> {
        let mut id: HashMap<String, usize> = HashMap::new();
        let mut adj: Vec<Vec<(usize, f64)>> = Vec::new();

        for (pair, &v) in equations.iter().zip(values.iter()) {
            let a = node_id(&pair[0], &mut id, &mut adj);
            let b = node_id(&pair[1], &mut id, &mut adj);
            adj[a].push((b, v));
            adj[b].push((a, 1.0 / v));
        }

        let mut res = Vec::new();
        for q in queries {
            match (id.get(&q[0]), id.get(&q[1])) {
                // 变量不在图中
                (None, _) | (_, None) => res.push(-1.0),
                (Some(&start), Some(&end)) => {
                    if start == end {
                        res.push(1.0);
                        continue;
                    }
                    // BFS 求路径乘积
                    let mut dist = vec![0f64; adj.len()];
                    let mut queue = VecDeque::new();
                    dist[start] = 1.0;
                    queue.push_back(start);
                    let mut ans = -1.0;
                    while let Some(u) = queue.pop_front() {
                        if u == end {
                            ans = dist[u];
                            break;
                        }
                        for &(v, w) in &adj[u] {
                            if dist[v] == 0.0 {
                                dist[v] = dist[u] * w;
                                queue.push_back(v);
                            }
                        }
                    }
                    res.push(ans);
                }
            }
        }
        res
    }
}

fn main() {
    let equations = vec![vec!["a".to_string(), "b".to_string()], vec!["b".to_string(), "c".to_string()]];
    let values = vec![2.0, 3.0];
    let queries = vec![
        vec!["a".to_string(), "c".to_string()],
        vec!["b".to_string(), "a".to_string()],
        vec!["a".to_string(), "e".to_string()],
        vec!["a".to_string(), "a".to_string()],
        vec!["x".to_string(), "x".to_string()],
    ];

    let r = Solution::calc_equation(equations, values, queries);
    assert_eq!(r.len(), 5);
    for (got, want) in r.iter().zip([6.0, 0.5, -1.0, 1.0, -1.0]) {
        assert!((got - want).abs() < 1e-9);
    }
    println!("✓ 测试通过!");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 建图后BFS求路径乘积。
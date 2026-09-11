// LeetCode 134. 加油站 (Gas Station)
//
// 题目描述：
// 在一条环路上有 n 个加油站，其中第 i 个加油站有汽油 gas[i] 升。
// 你有一辆油箱容量无限的汽车，从第 i 个加油站开往第 i+1 个加油站需要消耗汽油 cost[i] 升。
// 从一个加油站到另一个加油站消耗汽油量为 0。
// 如果从某个加油站出发，绕环路一圈，初始油箱 >= 0，则可以出发。
// 返回可以绕环路一圈的加油站的编号，如果不存在返回 -1。
//
// 示例：
// 输入：gas = [1,2,3,4,5], cost = [3,4,5,1,2]
// 输出：3

struct Solution;

impl Solution {
    pub fn can_complete_circuit(gas: Vec<i32>, cost: Vec<i32>) -> i32 {
        let mut total_tank = 0;
        let mut curr_tank = 0;
        let mut start = 0;

        for i in 0..gas.len() {
            let diff = gas[i] - cost[i];
            total_tank += diff;
            curr_tank += diff;

            if curr_tank < 0 {
                start = (i + 1) as i32;
                curr_tank = 0;
            }
        }

        if total_tank >= 0 { start } else { -1 }
    }
}

fn main() {
    assert_eq!(Solution::can_complete_circuit(vec![1, 2, 3, 4, 5], vec![3, 4, 5, 1, 2]), 3);
    println!("✓ 测试1通过: gas=[1,2,3,4,5], cost=[3,4,5,1,2] -> 3");

    assert_eq!(Solution::can_complete_circuit(vec![2, 3, 4], vec![3, 4, 3]), -1);
    println!("✓ 测试2通过: gas=[2,3,4], cost=[3,4,3] -> -1");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 如果总油量 >= 总消耗，一定有解。用贪心找起点。
//
// 图示：
//
//     gas  = [1, 2, 3, 4, 5]
//     cost = [3, 4, 5, 1, 2]
//     diff = [-2, -2, -2, 3, 3]
//
//     ┌─────────────────────────────────────────┐
//     │  站点:   0    1    2    3    4          │
//     │  diff:  -2   -2   -2    3    3         │
//     │                                          │
//     │  从站点0出发:                             │
//     │  curr_tank: -2 < 0, 不能从0出发         │
//     │                                          │
//     │  从站点3出发:                             │
//     │  站点3: curr_tank = 3                    │
//     │  站点4: curr_tank = 3+3 = 6             │
//     │  站点0: curr_tank = 6-2 = 4             │
//     │  站点1: curr_tank = 4-2 = 2             │
//     │  站点2: curr_tank = 2-2 = 0 ✓           │
//     └─────────────────────────────────────────┘
//
// 关键结论：
// 1. 如果 total_tank < 0，无解
// 2. 如果 total_tank >= 0，一定有解
// 3. curr_tank < 0 时，起点只能在之后的站点
//
// 时间复杂度：O(n)
// 空间复杂度：O(1)
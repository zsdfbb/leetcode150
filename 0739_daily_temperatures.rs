// LeetCode 739. 每日温度 (Daily Temperatures)
//
// 题目描述：
// 给定一个整数数组 temperatures，表示每天的温度，返回一个数组 answer，
// 其中 answer[i] 是指对于第 i 天，下一个更高温度出现在几天后。
// 如果气温在这之后都不会升高，请在该位置用 0 来代替。
//
// 示例：
// 输入：temperatures = [73,74,75,71,69,72,76,73]
// 输出：[1,1,4,2,1,1,0,0]

struct Solution;

impl Solution {
    pub fn daily_temperatures(temperatures: Vec<i32>) -> Vec<i32> {
        let n = temperatures.len();
        let mut answer = vec![0; n];
        let mut stack: Vec<usize> = Vec::new();

        for i in 0..n {
            while let Some(&j) = stack.last() {
                if temperatures[j] >= temperatures[i] {
                    break;
                }
                stack.pop();
                answer[j] = (i - j) as i32;
            }
            stack.push(i);
        }

        answer
    }
}

fn main() {
    assert_eq!(
        Solution::daily_temperatures(vec![73, 74, 75, 71, 69, 72, 76, 73]),
        vec![1, 1, 4, 2, 1, 1, 0, 0]
    );
    println!("✓ 测试1通过");

    assert_eq!(
        Solution::daily_temperatures(vec![30, 40, 50, 60]),
        vec![1, 1, 1, 0]
    );
    println!("✓ 测试2通过");

    assert_eq!(
        Solution::daily_temperatures(vec![30, 60, 90]),
        vec![1, 1, 0]
    );
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 单调栈。维护一个递减的栈，记录未找到更高温度的天数索引。
//
// 图示：
//
//     temperatures = [73, 74, 75, 71, 69, 72, 76, 73]
//
//     ┌─────────────────────────────────────────┐
//     │  i=0, temp=73: 栈空，压入              │
//     │  栈: [0]                               │
//     │                                          │
//     │  i=1, temp=74: 73<74, 弹出0            │
//     │  answer[0] = 1-0 = 1                   │
//     │  栈: [1]                               │
//     │                                          │
//     │  i=2, temp=75: 74<75, 弹出1            │
//     │  answer[1] = 2-1 = 1                   │
//     │  栈: [2]                               │
//     │                                          │
//     │  i=3, temp=71: 75>71, 压入             │
//     │  栈: [2, 3]                            │
//     │                                          │
//     │  i=4, temp=69: 71>69, 压入             │
//     │  栈: [2, 3, 4]                         │
//     │                                          │
//     │  i=5, temp=72: 弹出4,3                  │
//     │  answer[4] = 5-4 = 1                   │
//     │  answer[3] = 5-3 = 2                   │
//     │  75>72, 压入5                          │
//     │  栈: [2, 5]                            │
//     │                                          │
//     │  i=6, temp=76: 弹出5,2                  │
//     │  answer[5] = 6-5 = 1                   │
//     │  answer[2] = 6-2 = 4                   │
//     │  栈: [6]                               │
//     │                                          │
//     │  i=7, temp=73: 76>73, 压入             │
//     │  栈: [6, 7]                            │
//     │                                          │
//     │  结果: [1,1,4,2,1,1,0,0]               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
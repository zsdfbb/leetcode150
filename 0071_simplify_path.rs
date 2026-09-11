// LeetCode 71. 简化路径 (Simplify Path)
//
// 题目描述：
// 给你一个字符串 path，表示文件的绝对路径（以 '/' 开头），请你返回简化后的路径。
// 路径简化规则：
// 1. 以 '/' 分隔目录名
// 2. 一个 '.' 表示当前目录，'..' 表示上级目录
// 3. 多个 '/' 视为一个 '/'
// 4. 最后返回的路径以 '/' 开头，不以 '/' 结尾
//
// 示例：
// 输入：path = "/home//user/.././Documents/"
// 输出："/home/Documents"

struct Solution;

impl Solution {
    pub fn simplify_path(path: String) -> String {
        let mut stack: Vec<&str> = Vec::new();

        for part in path.split('/') {
            match part {
                "" | "." => {}
                ".." => {
                    stack.pop();
                }
                p => stack.push(p),
            }
        }

        if stack.is_empty() {
            return "/".to_string();
        }
        format!("/{}", stack.join("/"))
    }
}

fn main() {
    assert_eq!(
        Solution::simplify_path("/home//user/.././Documents/".to_string()),
        "/home/Documents"
    );
    println!("✓ 测试1通过");

    assert_eq!(Solution::simplify_path("/../".to_string()), "/");
    println!("✓ 测试2通过");

    assert_eq!(Solution::simplify_path("/home/".to_string()), "/home");
    println!("✓ 测试3通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 用栈处理路径。'..' 弹栈，其他有效目录名入栈。
//
// 图示：
//
//     path = "/home//user/.././Documents/"
//
//     split('/') = ['', 'home', '', 'user', '..', '.', 'Documents', '']
//
//     ┌─────────────────────────────────────────┐
//     │  part='' → 跳过                        │
//     │  part='home' → 入栈                    │
//     │  stack: ['home']                        │
//     │                                          │
//     │  part='' → 跳过                         │
//     │  part='user' → 入栈                     │
//     │  stack: ['home', 'user']               │
//     │                                          │
//     │  part='..' → 弹栈                       │
//     │  stack: ['home']                        │
//     │                                          │
//     │  part='.' → 跳过                        │
//     │  part='Documents' → 入栈               │
//     │  stack: ['home', 'Documents']          │
//     │                                          │
//     │  part='' → 跳过                         │
//     │                                          │
//     │  结果: '/' + 'home/Documents'           │
//     │       = '/home/Documents'               │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n)
// 空间复杂度：O(n)
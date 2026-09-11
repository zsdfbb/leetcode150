// LeetCode 97. 交错字符串 (Interleaving String)
//
// 题目描述：
// 给定三个字符串 s1、s2、s3，请你帮忙验证 s3 是否是由 s1 和 s2 交错形成的。
// 交错：s3 的所有字符都来自 s1 和 s2，且 s1 和 s2 的字符在 s3 中交替出现。
//
// 示例：
// 输入：s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"
// 输出：true

struct Solution;

impl Solution {
    pub fn is_interleave(s1: String, s2: String, s3: String) -> bool {
        let b1 = s1.as_bytes();
        let b2 = s2.as_bytes();
        let b3 = s3.as_bytes();
        let m = b1.len();
        let n = b2.len();
        if m + n != b3.len() {
            return false;
        }

        // dp[i][j] 表示 s1 的前 i 个字符和 s2 的前 j 个字符能否交错形成 s3 的前 i+j 个字符
        let cols = n + 1;
        let mut dp = vec![false; (m + 1) * cols];
        dp[0] = true;

        for i in 1..=m {
            dp[i * cols] = dp[(i - 1) * cols] && b1[i - 1] == b3[i - 1];
        }
        for j in 1..=n {
            dp[j] = dp[j - 1] && b2[j - 1] == b3[j - 1];
        }

        for i in 1..=m {
            for j in 1..=n {
                dp[i * cols + j] = (dp[(i - 1) * cols + j] && b1[i - 1] == b3[i + j - 1])
                    || (dp[i * cols + (j - 1)] && b2[j - 1] == b3[i + j - 1]);
            }
        }

        dp[m * cols + n]
    }
}

fn main() {
    assert!(
        Solution::is_interleave("aabcc".to_string(), "dbbca".to_string(), "aadbbcbcac".to_string())
            == true
    );
    println!("✓ 测试1通过: s3 = aadbbcbcac -> true");

    assert!(
        Solution::is_interleave("aabcc".to_string(), "dbbca".to_string(), "aadbbbaccc".to_string())
            == false
    );
    println!("✓ 测试2通过: s3 = aadbbbaccc -> false");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 二维DP。dp[i][j] 表示 s1 的前 i 个字符和 s2 的前 j 个字符能否交错形成 s3 的前 i+j 个字符。
//
// 图示：
//
//     s1 = "aabcc", s2 = "dbbca", s3 = "aadbbcbcac"
//
//     ┌─────────────────────────────────────────┐
//     │  检查 s3 的每个字符来自 s1 还是 s2     │
//     │                                          │
//     │  s3[0]='a' ← s1[0]='a' ✓              │
//     │  s3[1]='a' ← s1[1]='a' ✓              │
//     │  s3[2]='d' ← s2[0]='d' ✓              │
//     │  s3[3]='b' ← s2[1]='b' ✓              │
//     │  s3[4]='b' ← s2[2]='b' ✓              │
//     │  s3[5]='c' ← s1[2]='c' ✓              │
//     │  ...                                     │
//     └─────────────────────────────────────────┘
//
//     状态转移：
//     ┌─────────────────────────────────────────┐
//     │  dp[i][j] 有两种来源：                   │
//     │  ① 来自 s1: dp[i-1][j] 且 s1[i-1]==s3[i+j-1]│
//     │  ② 来自 s2: dp[i][j-1] 且 s2[j-1]==s3[i+j-1]│
//     │                                          │
//     │  任一成立即为 true                       │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(m × n)
// 空间复杂度：O(m × n)
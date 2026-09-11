// LeetCode 68. 文本左右对齐 (Text Justification)
//
// 题目描述：
// 给定一个单词数组 words 和一个长度 maxWidth ，重新排版单词，使其成为每行恰好有 maxWidth 个字符，
// 且左右两端对齐的文本。
// 你应该使用"贪心算法"放置单词：也就是说，尽可能多地往每行中放置单词。必要时可用空格 ' ' 填充，
// 使得每行恰好有 maxWidth 个字符。
// 要求：
// 1. 一行中的单词之间应使用单个空格分隔。
// 2. 最后一行：单词之间只用单个空格分隔，不插入额外空格。
// 3. 倒数第二行及之前的行：单词之间应均匀分配空格。如果某行单词间的空格不能均匀分配，
//    则左侧放置的空格数要多于右侧的空格数。
//
// 示例：
// 输入：words = ["This", "is", "an", "example", "of", "text", "justification."], maxWidth = 16
// 输出：
// [
//    "This    is    an",
//    "example  of text",
//    "justification.  "
// ]

struct Solution;

impl Solution {
    pub fn full_justify(words: Vec<String>, max_width: i32) -> Vec<String> {
        let max_width = max_width as usize;
        let mut res = Vec::new();
        let n = words.len();
        let mut i = 0;

        while i < n {
            // 第 1 步：确定本行能放下的单词数 [i, j)
            let mut line_len = words[i].len();
            let mut j = i + 1;
            while j < n && line_len + 1 + words[j].len() <= max_width {
                line_len += 1 + words[j].len();
                j += 1;
            }

            let num_words = j - i;
            let total_chars: usize = (i..j).map(|k| words[k].len()).sum();
            let num_spaces = max_width - total_chars;

            let mut line = String::new();

            if j == n || num_words == 1 {
                // 情况 A：最后一行，或本行只有一个单词 → 左对齐
                line = words[i..j].join(" ");
                line.push_str(&" ".repeat(max_width - line.len()));
            } else {
                // 情况 B：均匀分配空格（左侧偏多）
                let slots = num_words - 1;            // 单词间的空位数
                let base = num_spaces / slots;        // 平均每段空格数
                let extra = num_spaces % slots;       // 左侧多出的"多 1 空格"段数
                for k in 0..slots {
                    line.push_str(&words[i + k]);
                    let sp = base + if k < extra { 1 } else { 0 };
                    line.push_str(&" ".repeat(sp));
                }
                line.push_str(&words[j - 1]);
            }

            res.push(line);
            i = j;
        }

        res
    }
}

fn main() {
    let v = |arr: &[&str]| arr.iter().map(|s| s.to_string()).collect::<Vec<_>>();

    let out = Solution::full_justify(
        v(&["This", "is", "an", "example", "of", "text", "justification."]),
        16,
    );
    assert_eq!(
        out,
        v(&["This    is    an", "example  of text", "justification.  "])
    );
    println!("✓ 测试1通过: 典型用例");

    let out2 = Solution::full_justify(v(&["What", "must", "be", "shall", "be."]), 12);
    assert_eq!(out2, v(&["What must be", "shall be.   "]));
    println!("✓ 测试2通过: 含最后一行场景");

    let out3 = Solution::full_justify(v(&["Science", "is", "what", "we", "understand"]), 20);
    assert_eq!(
        out3,
        v(&["Science  is  what we", "understand          "])
    );
    println!("✓ 测试3通过: 末行末尾补空格 + 普通行均匀分配");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 逐行贪心装单词。每一行先决定能装下哪些单词，然后分两种情况拼接：
// （1）最后一行或本行只有 1 个单词 → 左对齐，末尾补空格；
// （2）普通行 → 把总空格数均匀分到 (n-1) 个间隔，左侧间隔多 1 个空格（如果有余数）。
//
// 图示：
//
//     words = ["This", "is", "an", "example", ...], maxWidth = 16
//
//     ┌─────────────────────────────────────────┐
//     │  行 1: ["This","is","an"]              │
//     │    字母长度 4+2+2 = 8                   │
//     │    需补空格 = 16-8 = 8                   │
//     │    间隔数 = 2                            │
//     │    平均 = 8//2 = 4, 余数 = 0            │
//     │    分配: 4 空格 + 4 空格                 │
//     │    → "This    is    an"                 │
//     │                                         │
//     │  行 3 (最后一行): ["justification."]    │
//     │    左对齐 → "justification." + " "*2   │
//     └─────────────────────────────────────────┘
//
//     空格分配细节（普通行）：
//     ┌─────────────────────────────────────────┐
//     │  num_spaces = 8, slots = 2             │
//     │  base = 4, extra = 0                   │
//     │  间隔 0: 4                              │
//     │  间隔 1: 4                              │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(n × L)，n 为单词数，L 为 maxWidth（每行拼接 O(L)）。
// 空间复杂度：O(L)，res 与单行字符串的长度均不超过 maxWidth 的常数倍。
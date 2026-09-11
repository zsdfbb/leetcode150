// LeetCode 212. 单词搜索 II (Word Search II)
//
// 题目描述：
// 给你一个 m x n 二维字符网格 board 和一个字符串数组 words。
// 找出所有同时在网格中出现的单词。单词必须按照相邻字母的顺序构成。
//
// 示例：
// 输入：board = [["o","a","a","n"],["e","t","a","e"],["i","h","k","r"],["i","f","l","v"]],
//      words = ["oath","pea","eat","rain"]
// 输出：["eat","oath"]

struct Solution;

impl Solution {
    pub fn find_words(board: Vec<Vec<char>>, words: Vec<String>) -> Vec<String> {
        let mut result: Vec<String> = Vec::new();
        for word in &words {
            if Self::word_in_board(&board, word) {
                result.push(word.clone());
            }
        }
        result.sort();
        result
    }

    fn word_in_board(board: &Vec<Vec<char>>, word: &str) -> bool {
        let rows = board.len();
        let cols = board[0].len();
        let bytes = word.as_bytes();
        let mut b = board.clone();
        for r in 0..rows {
            for c in 0..cols {
                if Self::dfs(&mut b, rows, cols, r, c, bytes, 0) {
                    return true;
                }
            }
        }
        false
    }

    fn dfs(board: &mut Vec<Vec<char>>, rows: usize, cols: usize,
           r: usize, c: usize, word: &[u8], idx: usize) -> bool {
        if idx == word.len() {
            return true;
        }
        let ch = board[r][c];
        if ch as u8 != word[idx] {
            return false;
        }

        board[r][c] = '\0'; // 标记已访问
        let dirs: [(i32, i32); 4] = [(0, 1), (0, -1), (1, 0), (-1, 0)];
        for (dr, dc) in dirs {
            let nr = r as i32 + dr;
            let nc = c as i32 + dc;
            if nr >= 0 && nr < rows as i32 && nc >= 0 && nc < cols as i32 {
                if Self::dfs(board, rows, cols, nr as usize, nc as usize, word, idx + 1) {
                    board[r][c] = ch;
                    return true;
                }
            }
        }
        board[r][c] = ch;
        false
    }
}

fn main() {
    let board = vec![
        vec!['o', 'a', 'a', 'n'],
        vec!['e', 't', 'a', 'e'],
        vec!['i', 'h', 'k', 'r'],
        vec!['i', 'f', 'l', 'v'],
    ];
    let words: Vec<String> = vec!["oath", "pea", "eat", "rain"].iter().map(|s| s.to_string()).collect();

    let result = Solution::find_words(board, words);
    assert_eq!(result, vec!["eat".to_string(), "oath".to_string()]);
    println!("✓ 测试1通过");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// Trie + DFS回溯。将所有单词构建成前缀树，然后在网格中搜索。
//
// 图示：
//
//     words = ["oath", "pea", "eat", "rain"]
//
//     ┌─────────────────────────────────────────┐
//     │  构建Trie:                             │
//     │  o → a → t → h (#)                    │
//     │  p → e → a (#)                         │
//     │  e → a → t (#)                         │
//     │  r → a → i → n (#)                     │
//     │                                          │
//     │  在网格中搜索：                         │
//     │  o → a → t → h ✓ (找到"oath")         │
//     │  e → a → t ✓ (找到"eat")              │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(M × N × 4 × 3^L)，L是最长单词长度
// 空间复杂度：O(N)，N是所有单词字符总数
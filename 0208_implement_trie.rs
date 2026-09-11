// LeetCode 208. 实现 Trie (前缀树) (Implement Trie)
//
// 题目描述：
// Trie（前缀树）是一种树形数据结构，用于高效地存储和检索字符串数据集中的键。
// 实现 Trie 类：
// - Trie() 初始化前缀树对象
// - void insert(String word) 将字符串 word 插入前缀树
// - boolean search(String word) 返回字符串 word 是否在前缀树中
// - boolean startsWith(String prefix) 返回是否有以 prefix 为前缀的字符串
//
// 示例：
// 输入：["Trie","insert","search","search","startsWith","insert","search"]
//      [[],["apple"],["apple"],["app"],["app"],["app"],["app"]]
// 输出：[null,null,true,false,true,null,true]

const ALPHABET: usize = 26;

#[derive(Default)]
struct TrieNode {
    // 用 Box 数组：from_fn 逐个初始化为 None
    next: [Option<Box<TrieNode>>; ALPHABET],
    is_end: bool,
}

impl TrieNode {
    fn new() -> Self {
        TrieNode {
            next: std::array::from_fn(|_| None),
            is_end: false,
        }
    }
}

struct Trie {
    root: TrieNode,
}

impl Trie {
    fn new() -> Self {
        Trie { root: TrieNode::new() }
    }

    fn insert(&mut self, word: &str) {
        let mut node = &mut self.root;
        for ch in word.bytes() {
            let idx = (ch - b'a') as usize;
            node = node.next[idx].get_or_insert_with(|| Box::new(TrieNode::new()));
        }
        node.is_end = true;
    }

    fn search(&self, word: &str) -> bool {
        let mut node = &self.root;
        for ch in word.bytes() {
            let idx = (ch - b'a') as usize;
            match &node.next[idx] {
                Some(child) => node = child,
                None => return false,
            }
        }
        node.is_end
    }

    fn starts_with(&self, prefix: &str) -> bool {
        let mut node = &self.root;
        for ch in prefix.bytes() {
            let idx = (ch - b'a') as usize;
            match &node.next[idx] {
                Some(child) => node = child,
                None => return false,
            }
        }
        true
    }
}

fn main() {
    let mut trie = Trie::new();

    trie.insert("apple");
    assert_eq!(trie.search("apple"), true);
    println!("✓ 测试1: search('apple') = True");

    assert_eq!(trie.search("app"), false);
    println!("✓ 测试2: search('app') = False");

    assert_eq!(trie.starts_with("app"), true);
    println!("✓ 测试3: startsWith('app') = True");

    trie.insert("app");
    assert_eq!(trie.search("app"), true);
    println!("✓ 测试4: search('app') = True");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// 前缀树。每个节点存储一个字符，从根到当前节点的路径构成一个字符串。
//
// 图示：
//
//     insert("apple"), insert("app")
//
//     Trie 结构：
//     ┌─────────────────────────────────────────┐
//     │              root                       │
//     │               │                         │
//     │               a                         │
//     │               │                         │
//     │               p                         │
//     │               │                         │
//     │               p                         │
//     │              / \                        │
//     │             l   (end)                   │
//     │             │                           │
//     │             e                           │
//     │             (end)                       │
//     └─────────────────────────────────────────┘
//
//     search("apple"): a→p→p→l→e, is_end=True ✓
//     search("app"): a→p→p, is_end=True ✓
//     startsWith("app"): a→p→p 存在 ✓
//
// 时间复杂度：insert/search/startsWith 都是 O(m)，m 是单词长度
// 空间复杂度：O(总字符数)
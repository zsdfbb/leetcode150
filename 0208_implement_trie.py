"""
LeetCode 208. 实现 Trie (前缀树) (Implement Trie)

题目描述：
Trie（前缀树）是一种树形数据结构，用于高效地存储和检索字符串数据集中的键。
实现 Trie 类：
- Trie() 初始化前缀树对象
- void insert(String word) 将字符串 word 插入前缀树
- boolean search(String word) 返回字符串 word 是否在前缀树中
- boolean startsWith(String prefix) 返回是否有以 prefix 为前缀的字符串

示例：
输入：["Trie","insert","search","search","startsWith","insert","search"]
     [[],["apple"],["apple"],["app"],["app"],["app"],["app"]]
输出：[null,null,true,false,true,null,true]
"""


class TrieNode:
    def __init__(self):
        self.children = {}
        self.is_end = False


class Trie:
    def __init__(self):
        self.root = TrieNode()

    def insert(self, word: str) -> None:
        node = self.root
        for char in word:
            if char not in node.children:
                node.children[char] = TrieNode()
            node = node.children[char]
        node.is_end = True

    def search(self, word: str) -> bool:
        node = self.root
        for char in word:
            if char not in node.children:
                return False
            node = node.children[char]
        return node.is_end

    def startsWith(self, prefix: str) -> bool:
        node = self.root
        for char in prefix:
            if char not in node.children:
                return False
            node = node.children[char]
        return True


def test():
    trie = Trie()

    # 测试1
    trie.insert("apple")
    assert trie.search("apple") == True
    print("✓ 测试1: search('apple') = True")

    # 测试2
    assert trie.search("app") == False
    print("✓ 测试2: search('app') = False")

    # 测试3
    assert trie.startsWith("app") == True
    print("✓ 测试3: startsWith('app') = True")

    # 测试4
    trie.insert("app")
    assert trie.search("app") == True
    print("✓ 测试4: search('app') = True")

    print("\n所有测试通过!")


"""
===== 思路讲解 =====

核心思想：
前缀树。每个节点存储一个字符，从根到当前节点的路径构成一个字符串。

图示：

    insert("apple"), insert("app")

    Trie 结构：
    ┌─────────────────────────────────────────┐
    │              root                       │
    │               │                         │
    │               a                         │
    │               │                         │
    │               p                         │
    │               │                         │
    │               p                         │
    │              / \                        │
    │             l   (end)                   │
    │             │                           │
    │             e                           │
    │             (end)                       │
    └─────────────────────────────────────────┘

    search("apple"): a→p→p→l→e, is_end=True ✓
    search("app"): a→p→p, is_end=True ✓
    startsWith("app"): a→p→p 存在 ✓

时间复杂度：insert/search/startsWith 都是 O(m)，m 是单词长度
空间复杂度：O(总字符数)
"""

if __name__ == "__main__":
    test()

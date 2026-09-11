// LeetCode 133. 克隆图 (Clone Graph)
//
// 题目描述：
// 给你无向连通图中一个节点的引用，请你返回该图的深拷贝。
// 图中的每个节点都包含它的值 val 和其邻接表 neighbors。
//
// 示例：
// 输入：adjList = [[2,4],[1,3],[2,4],[1,3]]
// 输出：[[2,4],[1,3],[2,4],[1,3]]

use std::collections::{HashMap, HashSet};
use std::rc::Rc;
use std::cell::RefCell;

#[derive(Debug)]
struct Node {
    val: i32,
    neighbors: Vec<Rc<RefCell<Node>>>,
}

impl Node {
    fn new(val: i32) -> Self {
        Node { val, neighbors: Vec::new() }
    }
}

struct Solution;

impl Solution {
    // 返回 node 的深拷贝。Rc/RefCell 便于共享邻居；值唯一，故用 val 做映射键。
    pub fn clone_graph(node: Option<Rc<RefCell<Node>>>) -> Option<Rc<RefCell<Node>>> {
        let node = node?;

        // 第1遍：DFS 收集所有原节点，为每个值创建好克隆节点（暂无邻居）
        let mut map: HashMap<i32, Rc<RefCell<Node>>> = HashMap::new();
        let mut seen: HashSet<i32> = HashSet::new();
        let mut stack: Vec<Rc<RefCell<Node>>> = vec![node.clone()];
        while let Some(cur) = stack.pop() {
            let v = cur.borrow().val;
            if seen.contains(&v) {
                continue;
            }
            seen.insert(v);
            map.insert(v, Rc::new(RefCell::new(Node::new(v))));
            let neighbors = cur.borrow().neighbors.clone();
            for n in neighbors {
                stack.push(n);
            }
        }

        // 第2遍：按原图邻接关系建立克隆图的邻居
        let mut connected: HashSet<i32> = HashSet::new();
        let mut stack: Vec<Rc<RefCell<Node>>> = vec![node.clone()];
        while let Some(cur) = stack.pop() {
            let v = cur.borrow().val;
            if connected.contains(&v) {
                continue;
            }
            connected.insert(v);
            let clone = map.get(&v).unwrap().clone();
            let neighbors = cur.borrow().neighbors.clone();
            for n in neighbors {
                let nv = n.borrow().val;
                clone.borrow_mut().neighbors.push(map.get(&nv).unwrap().clone());
                stack.push(n);
            }
        }

        let v = node.borrow().val;
        map.get(&v).cloned()
    }
}

fn main() {
    // 构造图: 1-2-3-4-1 环
    let n1 = Rc::new(RefCell::new(Node::new(1)));
    let n2 = Rc::new(RefCell::new(Node::new(2)));
    let n3 = Rc::new(RefCell::new(Node::new(3)));
    let n4 = Rc::new(RefCell::new(Node::new(4)));
    n1.borrow_mut().neighbors.push(n2.clone());
    n1.borrow_mut().neighbors.push(n4.clone());
    n2.borrow_mut().neighbors.push(n1.clone());
    n2.borrow_mut().neighbors.push(n3.clone());
    n3.borrow_mut().neighbors.push(n2.clone());
    n3.borrow_mut().neighbors.push(n4.clone());
    n4.borrow_mut().neighbors.push(n1.clone());
    n4.borrow_mut().neighbors.push(n3.clone());

    let clone = Solution::clone_graph(Some(n1.clone())).unwrap();
    assert_eq!(clone.borrow().val, 1);
    assert_eq!(clone.borrow().neighbors.len(), 2);
    assert!(!Rc::ptr_eq(&clone, &n1));
    assert!(clone.borrow().neighbors.iter().all(|n| !Rc::ptr_eq(n, &n2) && !Rc::ptr_eq(n, &n4)));
    println!("✓ 测试1通过: 深拷贝（邻居是新节点且值正确）");

    assert!(Solution::clone_graph(None).is_none());
    println!("✓ 测试2通过: 空节点返回 None");

    println!("\n所有测试通过!");
}

// ===== 思路讲解 =====
//
// 核心思想：
// DFS + 哈希表。用 visited 记录已克隆的节点，避免重复。
//
// 图示：
//
//     1 — 2
//     |   |
//     4 — 3
//
//     ┌─────────────────────────────────────────┐
//     │  DFS克隆过程：                         │
//     │  克隆1 → {1: clone1}                  │
//     │  克隆2 → {1: clone1, 2: clone2}       │
//     │  克隆3 → {..., 3: clone3}             │
//     │  克隆4 → {..., 4: clone4}             │
//     │                                          │
//     │  建立邻居关系：                         │
//     │  clone1.neighbors = [clone2, clone4]  │
//     │  clone2.neighbors = [clone1, clone3]  │
//     │  ...                                    │
//     └─────────────────────────────────────────┘
//
// 时间复杂度：O(V + E)
// 空间复杂度：O(V)
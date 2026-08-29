"""
LeetCode 399. 除法求值 (Evaluate Division)

题目描述：
给你一个变量对数组 equations，每个变量对中，两个变量分别用字母表示。
再给你一个数值数组 values，其中 values[i] 表示 equations[i][0] 与 equations[i][1] 的比值。
最后给你一些问题 queries，根据已知信息返回结果。

示例：
输入：equations = [["a","b"],["b","c"]], values = [2.0,3.0],
     queries = [["a","c"],["b","a"],["a","e"],["a","a"],["x","x"]]
输出：[6.00000,0.50000,-1.00000,1.00000,-1.00000]
"""

from typing import List
from collections import defaultdict, deque


class Solution:
    def calcEquation(self, equations: List[List[str]], values: List[float], queries: List[List[str]]) -> List[float]:
        graph = defaultdict(dict)
        for (a, b), v in zip(equations, values):
            graph[a][b] = v
            graph[b][a] = 1 / v

        def bfs(start, end):
            if start not in graph or end not in graph:
                return -1.0
            if start == end:
                return 1.0
            visited = set()
            queue = deque([(start, 1.0)])
            visited.add(start)
            while queue:
                node, curr = queue.popleft()
                for neighbor, val in graph[node].items():
                    if neighbor == end:
                        return curr * val
                    if neighbor not in visited:
                        visited.add(neighbor)
                        queue.append((neighbor, curr * val))
            return -1.0

        return [bfs(q[0], q[1]) for q in queries]


def test():
    s = Solution()
    result = s.calcEquation([["a","b"],["b","c"]], [2.0,3.0], [["a","c"],["b","a"],["a","e"],["a","a"],["x","x"]])
    assert result == [6.0, 0.5, -1.0, 1.0, -1.0]
    print("✓ 测试通过!")


"""
===== 思路讲解 =====

建图后BFS求路径乘积。
"""

if __name__ == "__main__":
    test()

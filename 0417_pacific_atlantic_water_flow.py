"""
LeetCode 417. 太平洋大西洋水流问题 (Pacific Atlantic Water Flow)

题目描述：
有一个 m×n 的矩形岛屿与太平洋和大西洋相邻。雨水可以从岛屿边界流入海洋。
返回矩阵中那些既能流到太平洋又能流到大西洋的单元格的坐标。

示例：
输入：heights = [[1,2,2,3,5],[3,2,3,4,4],[2,4,5,3,1],[6,7,1,4,5],[5,1,1,2,4]]
输出：[[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]
"""

from typing import List
from collections import deque


class Solution:
    def pacificAtlantic(self, heights: List[List[int]]) -> List[List[int]]:
        if not heights:
            return []

        rows, cols = len(heights), len(heights[0])

        def bfs(starts):
            visited = set(starts)
            queue = deque(starts)
            while queue:
                r, c = queue.popleft()
                for dr, dc in [(0,1),(0,-1),(1,0),(-1,0)]:
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < rows and 0 <= nc < cols and (nr, nc) not in visited and heights[nr][nc] >= heights[r][c]:
                        visited.add((nr, nc))
                        queue.append((nr, nc))
            return visited

        pacific = set()
        atlantic = set()
        for i in range(rows):
            pacific.add((i, 0))
            atlantic.add((i, cols - 1))
        for j in range(cols):
            pacific.add((0, j))
            atlantic.add((rows - 1, j))

        return list(bfs(pacific) & bfs(atlantic))


def test():
    s = Solution()
    heights = [[1,2,2,3,5],[3,2,3,4,4],[2,4,5,3,1],[6,7,1,4,5],[5,1,1,2,4]]
    result = s.pacificAtlantic(heights)
    assert len(result) == 7
    print("✓ 测试通过!")


"""
===== 思路讲解 =====

从边界反向BFS，太平洋边界和大西洋边界分别扩展，取交集。
"""

if __name__ == "__main__":
    test()

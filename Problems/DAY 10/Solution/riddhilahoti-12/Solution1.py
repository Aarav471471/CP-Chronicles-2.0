from typing import List

class Solution:
    # Approach: Floyd-Warshall all-pairs shortest paths, then count neighbors within distanceThreshold for each city (using <= to break ties by largest city index).
    # Time Complexity: O(n^3)
    # Space Complexity: O(n^2)
    def findTheCity(self, n: int, edges: List[List[int]], distanceThreshold: int) -> int:
        INF = distanceThreshold + 1
        dist = [[INF] * n for _ in range(n)]

        for i in range(n):
            dist[i][i] = 0

        for u, v, w in edges:
            if w <= distanceThreshold:
                dist[u][v] = w
                dist[v][u] = w

        for k in range(n):
            dk = dist[k]
            for i in range(n):
                dik = dist[i][k]
                if dik >= INF:
                    continue
                di = dist[i]
                for j in range(n):
                    val = dik + dk[j]
                    if val < di[j]:
                        di[j] = val

        best_city = -1
        min_count = n + 1

        for i in range(n):
            count = 0
            for d in dist[i]:
                if d <= distanceThreshold:
                    count += 1
            if count <= min_count:
                min_count = count
                best_city = i

        return best_city
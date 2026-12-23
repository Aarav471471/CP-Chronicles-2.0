from typing import List

class Solution:
    # Approach: Bellman-Ford algorithm relaxed for exactly k + 1 iterations using a snapshot array to enforce at most k stops.
    # Time Complexity: O(k * E), where E is len(flights).
    # Space Complexity: O(n) for the distance arrays.
    def findCheapestPrice(self, n: int, flights: List[List[int]], src: int, dst: int, k: int) -> int:
        INF = float('inf')
        prices = [INF] * n
        prices[src] = 0

        for _ in range(k + 1):
            tmp = prices[:]
            updated = False
            for u, v, w in flights:
                if prices[u] == INF:
                    continue
                if prices[u] + w < tmp[v]:
                    tmp[v] = prices[u] + w
                    updated = True
            prices = tmp
            if not updated:
                break

        return -1 if prices[dst] == INF else prices[dst]
import sys

def solve():
    # Approach: Run Floyd-Warshall for all-pairs shortest paths; an edge (u, v, w) is in no shortest path iff dist[u][v] < w.
    # Time Complexity: O(N^3 + M)
    # Space Complexity: O(N^2 + M)
    data = sys.stdin.buffer.read().split()
    if not data:
        return

    n = int(data[0])
    m = int(data[1])

    INF = 10**9
    dist = [[INF] * n for _ in range(n)]
    for i in range(n):
        dist[i][i] = 0

    edges = []
    idx = 2
    for _ in range(m):
        u = int(data[idx]) - 1
        v = int(data[idx + 1]) - 1
        w = int(data[idx + 2])
        idx += 3
        edges.append((u, v, w))
        dist[u][v] = w
        dist[v][u] = w

    for k in range(n):
        dk = dist[k]
        for i in range(n):
            dik = dist[i][k]
            if dik == INF:
                continue
            di = dist[i]
            for j in range(n):
                val = dik + dk[j]
                if val < di[j]:
                    di[j] = val

    ans = sum(1 for u, v, w in edges if dist[u][v] < w)
    sys.stdout.write(f"{ans}\n")

if __name__ == "__main__":
    solve()
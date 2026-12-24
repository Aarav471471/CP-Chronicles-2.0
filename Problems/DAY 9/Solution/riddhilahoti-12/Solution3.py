import sys

def solve():
    # Approach: Transform edge weights to (c - p), find nodes that can reach N via reverse DFS, then run Bellman-Ford for max score and positive-cycle detection on nodes reaching N.
    # Time Complexity: O(N * M)
    # Space Complexity: O(N + M)
    data = sys.stdin.buffer.read().split()
    if not data:
        return

    n = int(data[0])
    m = int(data[1])
    p = int(data[2])

    edges = []
    rev_adj = [[] for _ in range(n + 1)]
    idx = 3
    for _ in range(m):
        u = int(data[idx])
        v = int(data[idx + 1])
        w = int(data[idx + 2]) - p
        idx += 3
        edges.append((u, v, w))
        rev_adj[v].append(u)

    can_reach_n = [False] * (n + 1)
    can_reach_n[n] = True
    stack = [n]
    while stack:
        u = stack.pop()
        for prev in rev_adj[u]:
            if not can_reach_n[prev]:
                can_reach_n[prev] = True
                stack.append(prev)

    NEG_INF = -10**18
    dist = [NEG_INF] * (n + 1)
    dist[1] = 0

    for _ in range(n - 1):
        updated = False
        for u, v, w in edges:
            if dist[u] != NEG_INF and dist[u] + w > dist[v]:
                dist[v] = dist[u] + w
                updated = True
        if not updated:
            break

    for u, v, w in edges:
        if dist[u] != NEG_INF and dist[u] + w > dist[v] and can_reach_n[v]:
            sys.stdout.write("-1\n")
            return

    ans = dist[n] if dist[n] > 0 else 0
    sys.stdout.write(f"{ans}\n")

if __name__ == "__main__":
    solve()
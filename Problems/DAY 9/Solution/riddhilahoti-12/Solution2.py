import sys

def solve():
    # Approach: Reverse-reachability BFS from n + Bellman-Ford for maximum score (n-1 relaxations, then n-th checks for positive cycles that can reach n).
    # Time Complexity: O(n * m)
    # Space Complexity: O(n + m)
    data = sys.stdin.buffer.read().split()
    if not data:
        return

    n = int(data[0])
    m = int(data[1])

    edges = []
    rev_adj = [[] for _ in range(n + 1)]
    idx = 2
    for _ in range(m):
        u = int(data[idx])
        v = int(data[idx + 1])
        w = int(data[idx + 2])
        idx += 3
        edges.append((u, v, w))
        rev_adj[v].append(u)

    # Mark all rooms that can reach room n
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

    # Relax all edges n - 1 times
    for _ in range(n - 1):
        updated = False
        for u, v, w in edges:
            if dist[u] != NEG_INF and dist[u] + w > dist[v]:
                dist[v] = dist[u] + w
                updated = True
        if not updated:
            break

    # Check if any positive cycle is both reachable from 1 and can reach n
    for u, v, w in edges:
        if dist[u] != NEG_INF and dist[u] + w > dist[v] and can_reach_n[v]:
            sys.stdout.write("-1\n")
            return

    sys.stdout.write(f"{dist[n]}\n")

if __name__ == "__main__":
    solve()
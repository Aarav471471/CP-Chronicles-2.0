import sys

def solve():
    # Approach: Reverse the deletion order and run Floyd-Warshall adding one vertex at a time, summing shortest paths among all added vertices after each step.
    # Time Complexity: O(n^3)
    # Space Complexity: O(n^2)
    data = sys.stdin.buffer.read().split()
    if not data:
        return

    n = int(data[0])
    dist = []
    idx = 1
    for _ in range(n):
        dist.append([int(x) for x in data[idx:idx + n]])
        idx += n

    order = [int(x) - 1 for x in data[idx:idx + n]]
    added = [False] * n
    ans = [0] * n

    for step in range(n - 1, -1, -1):
        k = order[step]
        added[k] = True
        dk = dist[k]

        for i in range(n):
            di = dist[i]
            dik = di[k]
            for j in range(n):
                val = dik + dk[j]
                if val < di[j]:
                    di[j] = val

        total = 0
        for i in range(n):
            if added[i]:
                di = dist[i]
                for j in range(n):
                    if added[j]:
                        total += di[j]
        ans[step] = total

    sys.stdout.write(" ".join(map(str, ans)) + "\n")

if __name__ == "__main__":
    solve()
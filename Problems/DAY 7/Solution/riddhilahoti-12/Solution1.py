
# Approach:
# The final remaining value can be obtained by XORing
# a pair of original array elements.
# Therefore, check every possible pair and find
# the maximum XOR value.

t = int(input())

for _ in range(t):
    n = int(input())
    a = list(map(int, input().split()))

    ans = 0

    for i in range(n):
        for j in range(i + 1, n):
            ans = max(ans, a[i] ^ a[j])

    print(ans)


# Time Complexity: O(n^2) per test case.
# Space Complexity: O(n) for storing the array.

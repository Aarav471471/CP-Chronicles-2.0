
# Approach:
# Construct the first n-3 elements using numbers from 1 to n-3.
# Add two large distinct numbers: 2^29 and 2^30.
# Calculate the final element as the XOR of all previous elements.
#
# This makes the XOR of the complete array equal to zero.
# Therefore, the XOR of odd-positioned elements equals
# the XOR of even-positioned elements.

t = int(input())

for _ in range(t):
    n = int(input())

    a = list(range(1, n - 2))

    a.append(1 << 29)
    a.append(1 << 30)

    last = 0
    for x in a:
        last ^= x

    a.append(last)

    print(*a)


# Time Complexity: O(n) per test case.
# Space Complexity: O(n) per test case.

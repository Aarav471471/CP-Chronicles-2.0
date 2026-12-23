import sys

def solve():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    
    t = int(data[0])
    out = []
    idx = 1
    
    for _ in range(t):
        n = int(data[idx])
        rK = int(data[idx + 1])
        cK = int(data[idx + 2])
        rD = int(data[idx + 3])
        cD = int(data[idx + 4])
        idx += 5
        
        if rK < rD:
            tr = rD
        elif rK > rD:
            tr = n - rD
        else:
            tr = 0
            
        if cK < cD:
            tc = cD
        elif cK > cD:
            tc = n - cD
        else:
            tc = 0
            
        out.append(str(tr if tr > tc else tc))
        
    sys.stdout.write("\n".join(out) + "\n")

if __name__ == "__main__":
    solve()
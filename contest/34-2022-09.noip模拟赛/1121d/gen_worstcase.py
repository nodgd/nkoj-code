import random
import sys

# Just a bunch of really long queries

assert(len(sys.argv) == 4)
n = int(sys.argv[1])
q = int(sys.argv[2]) 
p = int(sys.argv[3]) # how many queries of type 1

Q = []

for d2 in range(0, n):
    d = n-d2
    for i in range(0, n-d+1):
        if len(Q) == p:
            break
        Q.append((1, i+1, i+d))

for _ in range(q-p):
    if random.randint(0, 1) == 0:
        Q.append((2, 1, n-1, 2, n))
    else:
        Q.append((2, 1, n, 1, n))

random.shuffle(Q)

print(n, len(Q))
for row in Q:
    print(*row)


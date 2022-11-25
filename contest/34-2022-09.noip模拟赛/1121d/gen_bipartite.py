import random
import sys

# Random, but odd palindrome lengths

assert(len(sys.argv) == 4)
n = int(sys.argv[1])
q = int(sys.argv[2])
p = int(sys.argv[3]) # how many queries of type 1

# n = int(input())
# q = int(input()) 
# p = int(input()) # how many queries of type 1

Q = []

for _ in range(p):
    u = random.randrange(0, n)
    v = random.randrange(0, n)
    while u == v or u%2 != v%2:
        u = random.randrange(0, n)
        v = random.randrange(0, n)
    if u > v:
        (u, v) = (v, u)
    Q.append((1, u+1, v+1))

for _ in range(q-p):
    d = random.randint(1, n)
    x = random.randrange(0, n-d+1)
    a = random.randrange(0, n-d+1)
    Q.append((2, x+1, x+d, a+1, a+d))

random.shuffle(Q)

print(n, len(Q))
for row in Q:
    print(*row)


import random
import sys

# Periodic like 1 2 3 4 5 - 5 4 3 2 1 - 1 2 3 4 5 - 5 4 3 2 1 ...

assert(len(sys.argv) == 4)
n = int(sys.argv[1])
q = int(sys.argv[2]) 
p = int(sys.argv[3]) # period

Q = []

i = 1
while i + 2*p - 1 <= n:
    Q.append((1, i, i+2*p-1))
    i += p

while len(Q) < q:
    d = random.randint(1, n)
    if random.randint(0, 10) == 0:
        d = 1
    x = random.randrange(0, n-d+1)
    a = random.randrange(0, n-d+1)

    if len(Q) == q // 2:
        random.shuffle(Q)

    Q.append((2, x+1, x+d, a+1, a+d))


print(n, len(Q))
for row in Q:
    print(*row)


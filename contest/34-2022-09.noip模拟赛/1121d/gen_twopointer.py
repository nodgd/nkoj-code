import random
import sys

# Interval of palindrome that grows bigger and bigger

assert(len(sys.argv) == 4)
n = int(sys.argv[1])
q = int(sys.argv[2]) 
p = int(sys.argv[3]) # how many queries of type 1

x = random.randrange(0, n-1)
y = x+1
Q1 = []
for _ in range(p):
    Q1.append((1, x+1, y+1))
    if x == 0 and y == n-1:
        continue
    if y == n-1 or (x > 0 and random.randint(0, 1) == 0):
        x -= 1
    else:
        y += 1

Q2 = []
for _ in range(q-p):
    d = random.randint(1, n)
    x = random.randint(1, n-d+1)
    a = random.randint(1, n-d+1)
    Q2.append((2, x, x+d-1, a, a+d-1))

T = [1] * p + [2] * (q-p)
random.shuffle(T)
print(n, q)

x = 0
y = 0
for i in range(q):
    if T[i] == 1:
        print(*Q1[x])
        x += 1
    else:
        print(*Q2[y])
        y += 1


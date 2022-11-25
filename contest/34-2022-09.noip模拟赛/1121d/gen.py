import random
import math
import sys

assert(len(sys.argv) == 3)
n = int(sys.argv[1])
q = int(sys.argv[2])

# n = 10 ** 5
# q = 10 ** 5

print(n, q)

for i in range(q):
    if random.randint(1, 10) == 10:
        l, r = random.randint(1, n), random.randint(1, n)
        if r < l:
            l, r = r, l
        print(1, l, r)
    else:
        d = random.randint(1, int(math.sqrt(n)))
        s1 = random.randint(1, n - d)
        s2 = random.randint(1, n - d)
        if random.randint(1, 1000) != 1000:
            print(2, s1, s1 + d, s2, s2 + d)
        else:
            print(2, s1, s1 + d, s2, s2 + d - 1)


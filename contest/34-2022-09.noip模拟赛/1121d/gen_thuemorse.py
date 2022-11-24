import random
import sys


def get_tm(i, order):
    if order == 1:
        return []
    ans = get_tm(i, order-1)
    if order%2 == 0:
        ans.append((1, i+2**(order-1)-2, i+2**(order-1)+1))
    else:
        ans.append((1, i+2**(order-1)-2, i+2**(order-1)))
        ans.append((1, i+2**(order-1)-1, i+2**(order-1)+1))
    ans += get_tm(i + 2**(order-1), order-1)
    return ans


assert(len(sys.argv) == 4)
n = int(sys.argv[1])
q = int(sys.argv[2]) 
abba = int(sys.argv[3])

Q = get_tm(1, abba)
for i in range(2**abba, n):
    Q.append((1, i, i+1))

Q.append((2, 1, 2**abba, 2**abba+1, 2**(abba+1)))
Q.append((2, 1, 2**(abba-1), 2**(abba-1)+1, 2**abba))

while len(Q) < q:
    d = random.randint(1, n)
    x = random.randint(1, n-d+1)
    y = random.randint(1, n-d+1)
    Q.append((2, x, x+d-1, y, y+d-1))

print(n, len(Q))
for row in Q:
    print(*row)


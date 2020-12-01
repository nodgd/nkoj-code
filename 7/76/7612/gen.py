import os
import random

def rg(l: int, r: int, s: int = 1) -> list:
    return list(range(l, r, s))

def is_prime(x: int) -> int:
    i = 2
    while i * i <= x:
        if x % i == 0:
            return 0
        i += 2
    return 1
def max_k_prime(x: int, k: int) -> list:
    res = []
    x -= 1 - x % 2
    while len(res) < k:
        if is_prime(x) == 1:
            res.append(x)
        x -= 2
    return res

L = [
    rg(2, 7) + [11, 15, 16, 18, 19], 
    rg(2, 7) + rg(30, 35) + rg(60, 50, -1),
    rg(2, 7) + [random.randint(10, 300) for i in range(9)] \
        + rg(2 ** 8 - 2, 2 ** 8 + 2) \
        + [400, 398] + max_k_prime(400, 3),
    rg(2, 7) + [random.randint(300, 18000) for i in range(9)] \
        + rg(2 ** 14 - 2, 2 ** 14 + 2) \
        + [20000, 19998] + max_k_prime(20000, 3),
    rg(2, 7) + [random.randint(300, 980000) for i in range(9)] \
        + rg(2 ** 19 - 2, 2 ** 19 + 2) \
        + [1000000, 999998] + max_k_prime(1000000, 4)
]

N = sum([len(Li) for Li in L])
print(N, L)

for i in range(len(L)):
    for j in range(len(L[i])):
        with open('data/data%d-%d.in' % (i + 1, j + 1), 'w') as f:
            f.write(str(L[i][j]) + '\n');
        os.system('cp spj_nkoj.cpp data/data%d-%d.ans' % (i + 1, j + 1))


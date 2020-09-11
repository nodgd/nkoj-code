import os

def gcd(a, b):
    while b:
        t = a % b
        a = b
        b = t
    return a

def print_mat(a):
    n = len(a)
    m = len(a[0])
    for i in range(n):
        print("[ ", sep='', end='')
        for j in range(m):
            print("%20d, " % (a[i][j], ), sep='', end='')
        print("]\n", sep='', end='')
    print('\n', end='')

def det(a):
    n = len(a)
    res = [1, 1]
    # print("n =", n, "a =", a)
    for i in range(n):
        k = i
        while k < n and a[k][i] == 0:
            k += 1
        if i != k:
            t = a[i]
            a[i] = a[k]
            a[k] = t
            res[0] *= -1
        t = 0
        for j in range(i, n):
            t = gcd(t, a[i][j])
        for j in range(i, n):
            a[i][j] //= t
        res[0] *= t
        for k in range(i + 1, n):
            t = gcd(a[i][i], a[k][i])
            x = a[i][i] // t
            y = a[k][i] // t
            res[1] *= x
            for j in range(i, n):
                a[k][j] = a[k][j] * x - a[i][j] * y
    for i in range(n):
        res[0] *= a[i][i]
    res[0] //= res[1]
    print('f[%d] =' % (n, ), res[0])
    return res[0]

def solve(K, n):
    a = [[0 for i in range(n)] for i in range(n)]
    for i in range(n):
        for j in range(n):
            if abs(i - j) <= K:
                if i != j:
                    a[i][j] = -1
                    a[i][i] += 1
    for i in range(n):
        a[i].pop()
    a.pop()
    # print_mat(a)
    return det(a)

def run_gauss(K, M, f):
    print("M =", M)
    a =  [[f[K + i + j] for j in range(M + 1)] for i in range(M)]
    # print_mat(a)
    for i in range(M):
        k = i
        while k < M and a[k][i] == 0:
            k += 1
        if k == M:
            continue
        if k != i:
            t = a[i]
            a[i] = a[k]
            a[k] = t
        t = 0
        for j in range(i, M + 1):
            t = gcd(t, a[i][j])
        for j in range(i, M + 1):
            a[i][j] //= t
        for k in range(i + 1, M):
            t = gcd(a[i][i], a[k][i])
            x = a[i][i] // t
            y = a[k][i] // t
            for j in range(i, M + 1):
                a[k][j] = a[k][j] * x - a[i][j] * y
        # print_mat(a)
    b = [0 for i in range(M)]
    for i in range(M - 1, -1, -1):
        t = gcd(a[i][i], a[i][M])
        a[i][i] //= t
        a[i][M] //= t
        # print("b[%d] = %d / %d" % (i, a[i][M], a[i][i], ))
        if a[i][M] % a[i][i]:
            return None
        b[i] = a[i][M] // a[i][i]
        for k in range(i):
            a[k][M] -= a[k][i] * b[i]
    return b

def main():
    K = 5
    f = [0 for i in range(125)]
    for n in range(K, 121):
        f[n] = solve(K, n)
    print("f =", f)
    M = 2
    b = None
    while True:
        b = run_gauss(K, M, f)
        if b:
            break
        M += 1
    print("M =", M)
    print("b =", b)

    P = 65521
    fP = [(f[i] % P + P) % P for i in range(K + M)]
    bP = [(b[i] % P + P) % P for i in range(M)]
    print("fP =", fP)
    print("bP =", bP)

main()


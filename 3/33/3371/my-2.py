import os
import math

def calcul(n, m):
    x = 10 ** (m + 1000)
    ans = x
    y = 1
    i = 1
    while x >= y:
        x *= n
        y *= i
        i += 1
        ans += x // y

    len = int(math.ceil(n * math.log10(math.e)))
    ans = str(ans)
    ans = ans[0 : len] + '.' + ans[len : m]
    return ans


def gen():
    for T in range(1, 11):
        f = open('data/data' + str(T) + '.in', 'r')
        n, m = [int(x) for x in f.readline().strip().split(' ')]
        f.close()
        ans = calcul(n, m)
        print('n=%d, m=%d, ans=%s...' % (n, m, ans[:10]))
        f = open('data/data' + str(T) + '.out', 'w')
        f.write(ans + '\n')
        f.close()

def run():
    n, m = [int(x) for x in input().split(' ')]
    print(calcul(n, m))

run()



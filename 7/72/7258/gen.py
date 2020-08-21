import os
import random

N = [
    500, 700, 
    850, 1000,
    10 ** 5, 2 * 10 ** 5,
    4 * 10 ** 5, 6 * 10 ** 5,
    8 * 10 ** 5, 10 ** 6,

    3 * 10 ** 13, 10 ** 14,
    3 * 10 ** 14, 10 ** 15,
    3 * 10 ** 15, 10 ** 16,
    3 * 10 ** 16, 10 ** 17,
    3 * 10 ** 17, 10 ** 18,
]

for i in range(20):
    n = N[i]
    n -= random.randint(0, n // 5)
    print('data', i, n)
    f = open('data/data%d.in' % (i, ), 'w')
    f.write(str(n) + '\n')
    f.close()
    os.system('my-1.exe < data/data%d.in > data/data%d.out' % (i, i))
    os.system('cat data/data%d.out' % (i,))


    
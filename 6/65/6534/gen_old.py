import os
import math

for i in range(1, 18):
    # os.system('my-1.exe < old/TestData%03d.in > old/TestData%03d.ans' % (i, i))
    a = open('old/TestData%03d.out' % (i, )).readline().strip()
    b = open('old/TestData%03d.ans' % (i, )).readline().strip()
    print(a, b)


import os

n = [2, 3, 4, 10, 31, 32, 255, 256, 399, 400]

for i in range(len(n)):
    open('data/%d.in' % (i, ), 'w').write(str(n[i]))
    os.system('cp spj_nkoj.cpp data/%d.out' % (i, ))

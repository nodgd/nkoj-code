import os

os.system('g++ gen.cpp -o gen.exe -O2 && gen.exe')

for i in range(1, 5):
    for j in range(1, 100):
        fn = 'data/data%d-%02d' % (i, j)
        if os.path.exists(fn + '.in'):
            print('i=%d j=%d' % (i, j))
            os.system('my-1-tmp.exe < %s.in > %s.out' % (fn, fn))
            os.system('spj_lemon.exe %s.in %s.out xxx 5 con con' % (fn, fn))


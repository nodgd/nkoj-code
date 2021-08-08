import os

for i in range(1, 101):
    for j in range(1, 101):
        fn = 'data/data%d-%02d' % (i, j)
        if os.path.exists(fn + '.in'):
            os.system('my-1.exe < %s.in > %s.out' % (fn, fn))

import os

for i in range(1, 101):
    for j in range(1, 101):
        fn = 'data/data%d-%d' % (i, j)
        if os.path.exists(fn + '.in'):
            os.system('std.exe < %s.in > %s.out' % (fn, fn))
            print('ok', i, j)

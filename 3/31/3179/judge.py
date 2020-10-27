import os

fn = 'my-2'

os.system('g++ %s.cpp -o %s.exe -O2' % (fn, fn, ))
for i in range(1, 10):
    print('run on test %d' % (i,))
    os.system('%s.exe < data/%d.in > %s.out' % (fn, i, fn, ))
    os.system('fc data\\%d.out %s.out' % (i, fn, ))


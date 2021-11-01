import os

for i in range(1, 6):
    for j in range(1, 300):
        fn = 'data/%d-%d' % (i, j)
        if os.path.exists(fn + '.in'):
            print(fn, end=" ", flush=True)
            os.system('my-2.exe < %s.in > %s.out' % (fn, fn))
            # os.system('cp %s.in input.txt && cp %s.out output.txt' % (fn, fn))
            # os.system('spj_nkoj.exe')
            os.system('spj_lemon.exe %s.in %s.out xxx 1 spj_sco.out con' % (fn, fn))

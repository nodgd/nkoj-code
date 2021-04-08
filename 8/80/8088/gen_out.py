import os

os.system('rm -f data/*')
os.system('g++ gen.cpp -o gen.exe -O2')
os.system('gen.exe')

for p in range(1, 5):
    for q in range(100):
        fn = "data/data%d-%02d" % (p, q)
        if os.path.exists(fn + '.in'):
            os.system('my-1.exe < %s.in > %s.out' % (fn, fn))
            os.system('cp spj2_nkoj.cpp %s.ans' % (fn, ))

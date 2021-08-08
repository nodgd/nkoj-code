import os

for i in range(1, 10):
    for j in range(1, 100):
        fn = 'data/%d-%02d.in' % (i, j)
        if os.path.exists(fn):
            print(fn)
            os.system('cp %s input.txt' % (fn, ))
            os.system('my-1.exe < input.txt > output.txt')
            os.system('spj_nkoj.exe')


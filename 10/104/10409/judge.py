import os

for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('wa.exe < data/%s > wa.out' % (f, ))
            a = float(open('wa.out').readline().strip())
            b = float(open('data/' + g).readline().strip())
            print(f, abs(a - b))
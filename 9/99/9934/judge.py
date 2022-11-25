import os

os.system('g++ my-3.cpp -o my-3.exe -O2')
for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('my-3.exe < data/%s > my-3.out && fc my-3.out data\\%s' % (f, g))

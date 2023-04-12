import os

os.system('g++ nodgd_test.cpp guess_std.cpp -o guess.exe -O2')
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('guess.exe < data/%s > guess.out && fc guess.out data/%s' % (f, g))

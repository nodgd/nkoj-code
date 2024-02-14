import os

os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('spj_lemon.exe data/%s data/%s xxx 10 spj_sco.out spj_rep.out' % (f, g, ))
            print(f, open('spj_rep.out').read().strip())

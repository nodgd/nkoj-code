import os

os.system('g++ spj_help.cpp -o spj_help.exe -O2')
spj = open('spj_nkoj.cpp').readlines()
for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-2:] != 'in': continue
        print(f)
        g = f.replace('.in', '.out')
        h = f.replace('.in', '.ans')
        os.system('spj_help.exe data/%s data/%s > data/%s' % (f, g, h))
        open('data/' + h, 'a').writelines(spj)

import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('spj_lemon.exe data/%s data/%s data/%s 10 spj_sco.out spj_rep.out' % (f, g, g))
            input()

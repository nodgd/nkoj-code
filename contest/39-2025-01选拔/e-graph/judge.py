import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system(f'my-2.exe < data/{f} > my-2.out')
            os.system(f'spj_lemon.exe data/{f} my-2.out data/{g} 10 spj_sco.out spj_rep.out')
            sco = open('spj_sco.out').read().replace('\n', '<br>')
            rep = open('spj_rep.out').read().replace('\n', '<br>')
            print("    ", f, sco, rep)
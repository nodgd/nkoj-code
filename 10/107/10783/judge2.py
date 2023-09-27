import os

ans = []
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('cp data/%s input.txt && cp data/%s output.txt' % (f, g))
            os.system('spj_nkoj.exe > spj_rep.out')
            print(f, open('spj_rep.out').read().strip())
            os.system('cp spj_nkoj.cpp data/%s' % (f.replace('.in', '.ans'), ))


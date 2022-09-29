import os

spj = open('spj_nkoj.cpp', 'r').read()
for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            ans = open('data/' + g, 'r').readline().strip()
            print(f, ans)
            h = f.replace('.in', '.ans')
            open('data/' + h, 'w').write(spj.replace('0x0', ans))

import os

spj = open('spj_nkoj.cpp').read()
for pth, dirs, files in os.walk('data/'):
    for fi in files:
        if fi[-3:] != '.in': continue
        fo = fi.replace('.in', '.out')
        ans = open('data/' + fo).readline().strip()
        fa = fi.replace('.in', '.ans')
        open('data/' + fa, 'w').write(spj.replace('0x0', ans))


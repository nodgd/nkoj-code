import os

for path, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] != '.in': continue
        g = f.replace('.in', '.out')
        print(f, end=' ', flush=True)
        os.system('cp data/%s input.txt && cp data/%s output.txt && spj_nkoj.exe' % (f, g))
        x = open('data/' + g).read(1)
        if x == '0':
            os.system('mv data/%s data0/%s && mv data/%s data0/%s' % (f, f, g, g))
        else:
            h = f.replace('.in', '.ans')
            os.system('cp spj_nkoj.cpp data/%s' % (h, ))

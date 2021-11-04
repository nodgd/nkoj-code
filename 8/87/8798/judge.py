import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-2:] != 'in': continue
        # print(f)
        print(f, end=' ', flush=True)
        g = f.replace('.in', '.out')
        h = f.replace('.in', '.ans')
        os.system('cp data/%s input.txt' % (f,))
        os.system('cp data/%s output.txt' % (g,))
        os.system('cp data/%s spj.cpp' % (h, ))
        os.system('g++ spj.cpp -o spj.exe -O2 && spj.exe')
os.system('rm input.txt output.txt spj.cpp spj.exe')

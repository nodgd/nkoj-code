import os

os.system('g++ my-2.cpp -o my-2.exe -O2 -Wl,--stack=262144000')

for path, dirs, files in os.walk('data/'):
    for f in files:
        if f[-2:] != 'in': continue
        fi = f
        fa = f.replace('.in', '.ans')
        os.system('cp data/%s input.txt' % (fi, ))
        os.system('my-2.exe < input.txt > output.txt')
        os.system('cp data/%s my-spj.cpp' % (fa, ))
        os.system('g++ my-spj.cpp -o my-spj.exe -O2 -Wl,--stack=262144000')
        os.system('my-spj.exe')
        os.system('rm my-spj.cpp my-spj.exe input.txt output.txt')
    

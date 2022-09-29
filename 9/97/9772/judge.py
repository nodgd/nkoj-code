import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.ans')
            os.system('cp data/%s input.txt && cp data/%s spj.cpp' % (f, g))
            os.system('g++ spj.cpp -o spj.exe -O2 && std.exe < input.txt > output.txt && spj.exe > spj.out')
            res = open('spj.out', 'r').readline().strip()
            print(f, res)

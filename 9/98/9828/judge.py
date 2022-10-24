import os

for path,dirs,files in os.walk('data/'):
    for fi in files:
        if fi[-3:] == '.in':
            fo = fi.replace('.in', '.out')
            fa = fi.replace('.in', '.ans')
            os.system('cp data/%s input.txt && cp data/%s output.txt && cp data/%s spj.cpp && \
                g++ spj.cpp -o spj.exe -O2 -static && spj.exe > spj.out' % (fi, fo, fa))
            print(fi, open('spj.out', 'r').readline().strip())

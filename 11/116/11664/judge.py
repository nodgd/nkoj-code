import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('cp data/%s input.txt && cp data/%s output.txt' % (f, g))
            os.system('spj_nkoj.exe > spj.out')
            res = open('spj.out').read().replace('\n', '<br>')
            print(f, res)

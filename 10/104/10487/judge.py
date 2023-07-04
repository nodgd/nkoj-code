import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=262144000')
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('cp data/%s input.txt' % (f, ))
            os.system('cp data/%s output.txt' % (g, ))
            os.system('spj_nkoj.exe > spj_nkoj.out')
            res = open('spj_nkoj.out').read().replace('\n', ' ')
            print(f, res)
        # break
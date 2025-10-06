import os, datetime

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system(f'cp data/{f} input.txt && cp data/{g} output.txt')
            st = datetime.datetime.now()
            os.system('spj_nkoj.exe > spj.out')
            en = datetime.datetime.now()
            res = open('spj.out').read().replace('\n', '<br>')
            print(f, res, en - st)
            if res[0] != '1': break
import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for fi in files:
        if fi[-3:] == '.in':
            fo = fi.replace('.in', '.ans')
            os.system(f'cp data/{fi} input.txt && cp data/{fo} output.txt && spj_nkoj.exe > spj.out')
            res = open('spj.out').read().replace('\n', '<br>')
            print(fi, res)
            if res[0] != '1': break
            
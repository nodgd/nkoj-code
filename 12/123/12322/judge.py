import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
pass
for pth, dirs, files in os.walk('data/'):
    for fi in files:
        if fi[-3:] != '.in': continue
        fo = fi.replace('.in', '.out')
        if fi[:3] == 'yes':
            # os.system(f'cp data/{fi} input.txt && cp data/{fo} output.txt && spj_nkoj.exe > spj.out')
            # res = open('spj.out', 'r').read().replace('\n', '<br>')
            # print(fi, res)
            # if res[0] != '1': break
            os.system(f'cp spj_nkoj.cpp data/{fi[:-3]}.ans')
        else:
            pass

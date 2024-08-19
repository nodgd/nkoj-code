import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            gg = f.replace('.in', '.ans')
            os.system(f'cp data/{f} input.txt && cp data/{g} output.txt')
            os.system('spj_nkoj.exe > spj.out')
            os.system(f'cp spj_nkoj.cpp data/{gg}')
            print(f, open('spj.out').read().replace('\n', '<br>'))

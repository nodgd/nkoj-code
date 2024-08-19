import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            h = f.replace('.in', '.ans')
            os.system(f'cp data/{f} input.txt && cp data/{g} output.txt && cp spj_nkoj.cpp data/{h}')
            os.system('spj_nkoj.exe > spj.out')
            print(f, open('spj.out').read().replace('\n', '<br>'))

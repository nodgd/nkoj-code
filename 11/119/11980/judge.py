import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system(f'cp data/{f} input.txt & cp data/{g} output.txt & spj_nkoj.exe > spj.out')
            print(f, open('spj.out').read().replace('\n', '<br>'))

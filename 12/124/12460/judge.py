import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system(f'cp data/{f} input.txt')
            # os.system(f'cp data/{g} output.txt')
            os.system('ldl.exe < input.txt > output.txt')
            os.system(f'spj_nkoj.exe > spj.out')
            open('data/' + f.replace('.in', '.ans'), 'w').write('')
            res = open('spj.out').read().replace('\n', '<br>')
            print(f, res)
            if res[0] != '1': break
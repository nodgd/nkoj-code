import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            # os.system(f'cp data/{f} input.txt && std.exe < input.txt > output.txt && spj_nkoj.exe > spj.out')
            os.system(f'cp data/{f} input.txt && lyx.exe < input.txt > output.txt && spj_nkoj.exe > spj.out')
            res = open('spj.out').read().replace('\n', '<br>')
            print(f, res)
            # if res[0] != '1': break
            
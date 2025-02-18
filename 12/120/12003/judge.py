import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        os.system(f'cp data/{f} input.txt && std.exe < input.txt > output.txt && spj_nkoj.exe > spj.out')
        print(f, open('spj.out').read().replace('\n', '<br>'))

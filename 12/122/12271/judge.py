import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            os.system(f'cp data/{f} input.txt && std.exe < input.txt > output.txt && spj_nkoj.exe')
            
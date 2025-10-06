import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        g = f.replace('.in', '.out')
        os.system(f'std2.exe < data/{f} > std2.out && fc data\\{g} std2.out')

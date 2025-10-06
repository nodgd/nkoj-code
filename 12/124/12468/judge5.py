import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system(f'my-5.exe < data/{f} > my-5.out && fc data\\{g} my-5.out')

import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] != '.in': continue
        g = f.replace('.in', '.out')
        os.system(f'std.exe < data/{f} > data/{g}')

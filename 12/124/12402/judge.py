import os

for pth, dirs, files in os.walk('data/'):
    for fi in files:
        if fi[-3:] != '.in': continue
        fo = fi.replace('.in', '.out')
        fa = fi.replace('.in', '.ans')
        # os.system(f'cp data/{fi} input.txt & cp data/{fo} output.txt & cp data/{fa} spj.cpp & g++ spj.cpp -o spj.exe -O2 -Wl,--stack=524288000 & spj.exe')
        os.system(f'cp data/{fi} input.txt & std.exe < input.txt > output.txt & cp data/{fa} spj.cpp & g++ spj.cpp -o spj.exe -O2 -Wl,--stack=524288000 & spj.exe')



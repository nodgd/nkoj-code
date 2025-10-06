import os

# os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
spj = open('spj_nkoj.cpp').read()
for pth, dirs, files in os.walk('./'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            h = f.replace('.in', '.ans')
            open('data/' + h, 'w').write(spj.replace('0x0', open('data/' + g).readline().strip()))
            # os.system(f'cp data/{f} input.txt & cp data/{g} output.txt && spj_nkoj.exe')

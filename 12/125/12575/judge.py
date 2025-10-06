import os

os.system('g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=5242888000')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.ans')
            os.system(f'cp data/{f} input.txt')
            os.system('my-1.exe < input.txt > output.txt')
            os.system('spj_nkoj.exe > spj.out')
            res = open('spj.out').read().replace('\n', '<br>')
            print(f, res)
            if res[0] != '1': break
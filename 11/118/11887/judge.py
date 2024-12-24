import os

code = ['ljr', 'hyx', 'fyz', 'yxz']
# for c in code:
#     os.system(f'g++ {c}.cpp -o {c}.exe -O2 -Wl,--stack=524288000')

os.system('g++ gen_ex.cpp -o gen_ex.exe -O2')
os.system('gen_ex.exe')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            print(f, flush=True)
            for c in code:
                os.system(f'{c}.exe < data/{f} > {c}.out')
            for c in code[1:]:
                os.system(f'fc {code[0]}.out {c}.out')
            g = f.replace('.in', '.out')
            os.system(f'cp {code[0]}.out data/{g}')

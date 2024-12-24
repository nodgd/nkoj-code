import os, time

code = ['std1', 'std2', 'std3', 'hyx']

for c in code:
    os.system(f'g++ {c}.cpp -o {c}.exe -O2 -Wl,--stack=524288000')

for pth, dirs, files in os.walk('data/'):
    for f in files:
        for c in code:
            st_time = time.perf_counter()
            os.system(f'{c}.exe < data/{f} > {c}.out')
            en_time = time.perf_counter()
            print(f, c, en_time - st_time, flush=True)
        for c in code:
            if c == code[0]: continue;
            os.system(f'fc {code[0]}.out {c}.out')

        
        
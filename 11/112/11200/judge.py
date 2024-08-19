import os

name = 'std2'
os.system(f'g++ {name}.cpp -o {name}.exe -O2 -Wl,--stack=524288000')
for i in range(1, 14):
    # os.system(f'{name}.exe < data/{i}.in > data/{i}.out')
    os.system(f'{name}.exe < data/{i}.in > {name}.out && fc data\\{i}.out {name}.out')



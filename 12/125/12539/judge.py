import os

name = 'my-1'
os.system(f'g++ {name}.cpp -o {name}.exe -O2 -Wl,--stack=524288000')
for i in range(1, 5):
    os.system(f'{name}.exe < data/{i}.in > {name}.out && fc {name}.out data\\{i}.out')

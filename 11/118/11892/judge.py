import os

for i in range(1, 21):
    print('case', i, end=' ', flush=True)
    os.system(f'gen_va.exe < d/{i}.in > gen.out')



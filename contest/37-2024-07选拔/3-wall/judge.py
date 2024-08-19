import os

os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2')
for i in range(1, 24):
    os.system(f'spj_lemon.exe data/{i}.in data/{i}.out data/{i}.out 100 spj_sco.out spj_rep.out')
    print(i, open('spj_sco.out').read().replace('\n', '<br>'), open('spj_rep.out').read().replace('\n', '<br>'))

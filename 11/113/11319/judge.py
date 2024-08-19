import os

for i in range(1, 9):
    os.system(f'cp data/{i}.in input.txt')
    os.system(f'cp spj_nkoj.cpp data/{i}.out')
    os.system('std.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe > spj_nkoj.out')
    print(open('spj_nkoj.out').read().replace('\n', '<br>'))



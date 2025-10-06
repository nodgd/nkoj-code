import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
for i in range(1, 21):
    os.system(f'cp data/sort{i}.in input.txt')
    # os.system(f'cp data/sort{i}.ans output.txt')
    os.system('std.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe > spj.out')
    # os.system(f'cp spj_nkoj.cpp data/sort{i}.out')
    res = open('spj.out', 'r').read().replace('\n', '<br>')
    print(i, res)



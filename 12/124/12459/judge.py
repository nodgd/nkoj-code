import os

os.system('g++ std.cpp grader.cpp -o std.exe -O2')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        os.system(f'cp data/{f} input.txt && std.exe < input.txt > output.txt && spj_nkoj.exe > spj.out')
        res = open('spj.out').read().replace('\n', '<br>')
        print(f, res)
        if res[0] != '1': break

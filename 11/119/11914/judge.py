import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
os.system('g++ lyx.cpp -o lyx.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            os.system('cp data/%s input.txt' % (f, ))
            os.system('lyx.exe < input.txt > output.txt')
            os.system('spj_nkoj.exe > spj.out')
            print(f, open('spj.out').read().replace('\n', '<br>'))

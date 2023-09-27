import os

name = 'std2'
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
os.system('g++ %s.cpp -o %s.exe -O2' % (name, name, ))

for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] != '.in': continue
        os.system('cp data/%s input.txt' % (f, ))
        os.system('%s.exe < input.txt > output.txt' % (name, ))
        os.system('spj_nkoj.exe > spj.out')
        print(f, open('spj.out').read().replace('\n', '\\n'))
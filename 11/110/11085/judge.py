import os

name = 'std'
os.system('g++ %s.cpp -o %s.exe -O2' % (name, name))
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            print(f, end=' ', flush=True)
            os.system('cp data/%s input.txt && %s.exe < input.txt > output.txt && spj_nkoj.exe && cp spj_nkoj.cpp data/%s' % (f, name, f.replace('.in', '.out')))

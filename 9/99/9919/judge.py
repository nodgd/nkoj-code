import os

os.system('g++ std.cpp -o std.exe -O2')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for path,dirs,files in os.walk('data/'):
    for f in files:
        os.system('cp data/%s input.txt' % (f, ))
        os.system('std.exe < input.txt > output.txt')
        os.system('spj_nkoj.exe > spj_nkoj.out')
        print(f, open('spj_nkoj.out', 'r').readline().strip())
        os.system('cp spj_nkoj.cpp data/%s' % (f.replace('.in', '.out'), ))

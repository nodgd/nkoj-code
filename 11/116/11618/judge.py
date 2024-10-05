import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] != '.in': continue
        os.system('cp data/%s input.txt' % (f, ))
        os.system('std.exe < input.txt > output.txt')
        os.system('spj_nkoj.exe > spj.out')
        res = open('spj.out').read().replace('\n', '<br>')
        print(f, res)

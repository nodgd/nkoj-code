import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            # os.system('cp data/%s input.txt && my-1.exe < input.txt > output.txt && spj_nkoj.exe > spj.out' % (f, ))
            os.system('spj_lemon.exe data/%s data/%s xxx 10 spj.out spj_rep.out' % (f, f.replace('.in', '.out'), ))
            res = open('spj.out').read().replace('\n', '<br>')
            print(f, res)
            if res[0] != '1': break

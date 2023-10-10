import os

os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2')
for i in range(1, 11):
    os.system('spj_lemon.exe data/%d.in data/%d.out xxx 10 spj_sco.out spj_rep.out' % (i, i, ))
    print(open('spj_sco.out').read().strip(), open('spj_rep.out').read().strip())

import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=998244353')
for i in range(1, 11):
    os.system('cp data/difference%d.in input.txt' % (i, ))
    os.system('cp data/difference%d.out output.txt' % (i, ))
    os.system('spj_nkoj.exe')

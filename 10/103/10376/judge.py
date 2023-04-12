import os

os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=262144000')
os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2 -Wl,--stack=262144000')

for i in range(1, 11):
    os.system('std.exe < data/%d.in > std.out' % (i, ))
    os.system('spj_lemon.exe data/%d.in std.out data/%d.out 10 spj_sco.out spj_rep.out' % (i, i, ))
    print(i, open('spj_rep.out').read().strip())

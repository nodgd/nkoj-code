import os

os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2 -Wl,--stack=262144000')
for i in range(88, 89):
    os.system('my-1.exe < data/%d.in > my-1.out' % (i, ))
    os.system('spj_lemon.exe data/%d.in my-1.out data/%d.out 1 spj_sco.out spj_rep.out' % (i, i))
    print(i, open('spj_sco.out').readline().strip())

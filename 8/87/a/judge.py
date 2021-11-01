import os

os.system('g++ my-1.cpp -o my-1.exe -O2')
os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2')
for i in range(1, 11):
    os.system('my-1.exe < data/%d.in > my-1.out' % (i, ))
    os.system('spj_lemon.exe data/%d.in my-1.out data/%d.ans 10 spj_sco.out spj_rep.out' % (i, i ))
    print(i, open('spj_rep.out').readline().strip())

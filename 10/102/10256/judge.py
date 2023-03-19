import os

os.system('g++ my-1.cpp -o my-1.exe -O2')
os.system('g++ spj_my.cpp -o spj_my.exe -O2')
for i in range(1, 7):
    os.system('my-1.exe < tree%d.in > my-1.out' % (i, ))
    os.system('spj_my.exe tree%d.in my-1.out tree%d.ans' % (i, i))

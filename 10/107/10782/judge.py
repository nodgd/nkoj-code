import os

os.system('g++ my-1.cpp -o my-1.exe -O2')
os.system('g++ my-2.cpp -o my-2.exe -O2')

for i in range(1, 11):
    os.system('my-1.exe < data/%d.in > my-1.out' % (i, ))
    os.system('my-2.exe < data/%d.in > my-2.out' % (i, ))
    res = os.system('fc my-1.out my-2.out')
    if res: break
import os

os.system('g++ my-1.cpp -o my-1.exe -O2')

for i in range(1, 13):
    os.system('my-1.exe < data/TestData%03d.in > my-1.out' % (i, ))
    os.system('fc data\\TestData%03d.out my-1.out' % (i, ))

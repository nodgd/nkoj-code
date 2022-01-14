import os
import datetime

os.system('g++ my-2.cpp -o my-2.exe -O2')
for i in range(1, 95):
    print('i =', i);
    os.system('my-2.exe < data/%d.in > my-2.out' % (i, ))
    os.system('fc my-2.out data/%d.ans' % (i, ))



import os

for i in range(1, 26):
    os.system('my-5.exe < data/TestData%03d.in > my-5.out' % (i, ))
    res = os.system('fc data\\TestData%03d.out my-5.out' % (i, ))
    if res:
        break

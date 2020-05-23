import os

os.system('g++ my-1.cpp -o my-1.exe -Wl,--stack=256000000')
for i in range(1, 21):
    os.system('my-1.exe < data/data%d.in > my-1.out' % (i, ))
    os.system('fc my-1.out data/data%d.out' % (i, ))

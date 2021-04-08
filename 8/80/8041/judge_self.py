import os

os.system('g++ my-1.cpp -o my-1.exe -O2')
os.system('g++ my-baoli.cpp -o my-baoli.exe -O2')

for i in range(1, 11):
    os.system('my-1.exe < data/data%d.in > data/data%d.out' % (i, i, ))

for i in range(1, 11):
    os.system('my-baoli.exe < data/data%d.in > my-baoli.out' % (i, ))
    os.system('fc my-baoli.out data/data%d.out' % (i, ))



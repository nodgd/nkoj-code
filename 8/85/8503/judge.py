import os

for j in range(1, 4):
    os.system('g++ cactus%d.cpp -o cactus%d.exe -O2 -Wl,--stack=262144000' % (j, j, ))

for i in range(1, 11):
    # for j in range(1, 4):
    #     os.system('cactus%d.exe < data/%d.in > cactus%d.out' % (j, i, j, ))
    # os.system('fc cactus3.out cactus2.out')
    os.system('cactus2.exe < data/%d.in > data/%d.out' % (i, i, ))

import os

for i in range(1, 6):
    os.system('william.exe < data/%d-01.in > data/%d-01.out' % (i, i))
    os.system('sthing.exe < data/%d-01.in > data/%d-01.ans' % (i, i))

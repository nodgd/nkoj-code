import os

for i in range(1, 21):
    os.system('my-1.exe < data/%d.in > data/%d.out' % (i, i))

import os

for i in range(1, 11):
    os.system('std1.exe < data/%d.in > std1.out' % (i, ))
    os.system('std3.exe < data/%d.in > std3.out' % (i, ))
    os.system('fc std1.out std3.out')

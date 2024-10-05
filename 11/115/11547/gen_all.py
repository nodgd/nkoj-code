import os

for i in range(1, 9):
    os.system('start /B my-baoli.exe < data/TestData%03d.in > data/TestData%03d.out' % (i, i, ))

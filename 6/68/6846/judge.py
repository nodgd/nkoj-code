import os

for i in range(1, 12):
    os.system('std.exe < data/%d.in > data/%d.ans' % (i, i))

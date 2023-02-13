import os

os.system('g++ std3.cpp -o std.exe -O2')
for i in range(1, 11):
    os.system('std.exe < data/%d.in > std.out && fc data\\%d.out std.out' % (i, i))

import os

os.system('g++ d2.cpp -o std.exe -O2 -Wl,--stack=262144000')
for i in range(1, 11):
    os.system('std.exe < data/%d.in > std.out && fc std.out data\\%d.out' % (i, i))

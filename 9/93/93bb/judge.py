import os
os.system('g++ std.cpp -o std.exe -O2')
for i in range(1, 21):
    os.system('std.exe < data/%d.in > std.out' % (i, ))
    os.system('fc data\\%d.out std.out' % (i, ))
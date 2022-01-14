import os

os.system('g++ gen.cpp -o gen.exe -O2 && gen.exe')
os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=262144000')
for i in range(1, 21):
    print('std: i=%d' % (i, ))
    os.system('std.exe < data/%d.in > data/%d.ans' % (i, i ))


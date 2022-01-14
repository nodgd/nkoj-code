import os

os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=262144000')
for i in range(1, 7):
    for j in range(1, 100):
        f = "data/%d-%02d" % (i, j)
        if not os.path.exists(f + '.in'): continue
        os.system('std.exe < %s.in > %s.ans' % (f, f))

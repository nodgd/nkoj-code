import os

os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2')
os.system('g++ std.cpp -o std.exe -O2')
for i in range(1, 10):
    for j in range(1, 100):
        f = "data/%d-%02d.in" % (i, j)
        if not os.path.exists(f): continue
        g = f.replace('.in', '.out')
        os.system('std.exe < %s > %s' % (f, g))
        print(f)

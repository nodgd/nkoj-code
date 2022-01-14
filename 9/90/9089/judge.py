import os

os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2')
os.system('g++ std.cpp -o std.exe -O2')
for i in range(1, 10):
    for j in range(1, 100):
        f = "data/%d-%02d.in" % (i, j)
        if not os.path.exists(f): continue
        g = f.replace('.in', '.out')
        os.system('std.exe < %s > %s' % (f, g))
        os.system('spj_lemon.exe %s %s xxx 10 spj_sco.out spj_rep.out' % (f, g))
        # os.system('cp spj_nkoj.cpp %s' % (g, ))
        sco = open('spj_sco.out', 'r').readline().strip()
        rep = open('spj_rep.out', 'r').readline().strip()
        print(f, sco, rep)

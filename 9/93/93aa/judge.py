import os
os.system('g++ std.cpp -o std.exe -O2')
os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2')
for i in range(1, 21):
    os.system('std.exe < data/%d.in > std.out' % (i, ))
    os.system('spj_lemon.exe data/%d.in std.out data/%d.out 5 spj_sco.out spj_rep.out' % (i, i))
    print("testcase %d: [%s][%s]" % (i, open('spj_sco.out', 'r').read(), open('spj_rep.out', 'r').read()))
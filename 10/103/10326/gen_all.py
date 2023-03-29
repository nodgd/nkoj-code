import os

g = open('gen_nkoj.cpp', 'r').read()
s = open('spj_nkoj.cpp', 'r').read()

for sid in range(1, 6):
    m = [1, 5, 5, 5, 3][sid - 1]
    for pid in range(1, m + 1):
        gg = g.replace('0x0', str(sid * 100 + pid)).replace('0x1', str(sid))
        open('data/%d-%d.in' % (sid, pid), 'w').write(gg)
        open('data/%d-%d.out' % (sid, pid), 'w').write(s)

import os

for i in range(1, 21):
    os.system('spj_lemon.exe data/%d.in data/%d.out data/%d.out 5 spj_sco.out spj_rep.out' % (i, i, i, ))
    print(i, open('spj_rep.out').read().strip())

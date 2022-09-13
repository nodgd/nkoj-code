import os

for i in range(1, 51):
    os.system('cp data/%d.in input.txt && cp data/%d.ans output.txt' % (i, i))
    os.system('spj_lemon.exe input.txt output.txt xxx 10 spj_sco.out spj_rep.out')
    rep = open('spj_rep.out', 'r').read().strip()
    print('data', i, rep)

for i in range(1, 3):
    os.system('cp sample/conveyer%d.in input.txt && cp sample/conveyer%d.ans output.txt' % (i, i))
    os.system('spj_lemon.exe input.txt output.txt xxx 10 spj_sco.out spj_rep.out')
    rep = open('spj_rep.out', 'r').read().strip()
    print('sample', i, rep)
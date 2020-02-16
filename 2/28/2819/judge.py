import os

for i in [1,2,3,4,5,6,11,12,13,14,15,16,17]:
    os.system('cp data/data%d.in INPUT.TXT' % (i, ))
    os.system('my-1.exe < INPUT.TXT > OUTPUT.TXT')
    os.system('spj.exe')
    os.system('cp spj.c data/data%d.out' % (i, ))

os.system('rm INPUT.TXT OUTPUT.TXT')

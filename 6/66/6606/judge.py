import os

for i in range(1, 29):
    os.system('cp data/data%d.in INPUT.TXT' % (i, ))
    os.system('my-2.exe < INPUT.TXT > OUTPUT.TXT')
    os.system('spj.exe')

    # print('judge', i, flush=True)
    # os.system('my-1.exe < data/data%d.in' % (i, ))

    # os.system('cp data/data%d.in data-up/data%d.in' % (i, i, ))
    # os.system('cp spj.c data-up/data%d.out' % (i, ))

    # a = open('data/data%d.in' % (i, )).readline().strip()
    # print(a)

# os.system('rm INPUT.TXT OUTPUT.TXT')
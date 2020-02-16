import os

a = open('ls.log').readlines()
a = [ai.strip() for ai in a]

os.system('rm spj.out')

id = 0
for ai in a:
    bi = ai.replace('in', 'out')
    if ai == bi:
        continue
    print('judge', ai)
    # os.system('cp data/' + ai + " INPUT.TXT")
    # os.system('my-1.exe < INPUT.TXT > OUTPUT.TXT')
    # os.system('spj.exe')
    id += 1
    os.system('cp data/' + ai + ' data/data%d.in' % (id, ))
    os.system('cp spj.c data/data%d.c' % (id, ))


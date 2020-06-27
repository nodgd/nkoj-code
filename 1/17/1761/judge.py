import os

os.system('g++ my-1.cpp -o my-1.exe')
os.system('gcc spj.c -o spj.exe')

for i in range(100):
    if os.path.exists('data/data%d.in' % (i, )):
        print('i =', i)
        os.system('cp data/data%d.in INPUT.TXT' % (i, ))
        os.system('my-1.exe < INPUT.TXT > OUTPUT.TXT')
        os.system('spj.exe')
        os.system('cp spj.c data/data%d.out' % (i, ))

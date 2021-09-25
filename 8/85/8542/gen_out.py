import os

x = 0
y = 0
for path, dir, file in os.walk('data/'):
    for f in file:
        if f[-2:] == 'in':
            s = open('data/' + f.replace('.in', '.ans'), 'r').readline().strip()
            if s == 'impossible':
                x += 1
                print('A', f, x)
                os.system('mv data/%s data/A%d.in' % (f, x))
                os.system('mv data/%s data/A%d.out' % (f.replace('.in', '.ans'), x))
            else:
                y += 1
                print('B', f, y)
                os.system('mv data/%s data/B%d.in' % (f, y))
                os.system('rm data/%s' % (f.replace('.in', '.ans'), ))
                os.system('cp spj_nkoj.cpp data/B%d.out' % (y, ))

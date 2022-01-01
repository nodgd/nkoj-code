import os

for path, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] != '.in':
            continue
        g = f.replace('.in', '.ans')
        os.system('std.exe < data/%s > data/%s' % (f, g))
        os.system('std2.exe < data/%s > std2.out' % (f, ))
        os.system('fc data\\%s std2.out' % (g, ))

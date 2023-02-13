import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('std2.exe < data/%s > std2.out && fc std2.out data\\%s' % (f, g))

import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('my-2.exe < data/%s > my-1.out && fc data\\%s my-1.out' % (f, g))

import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-4:] == '.out' or f[-4:] == '.ans':
            g = f.replace('.out', '.in').replace('.ans', '.in')
            print(f, g)
            os.system('my-1.exe < data/%s > data/%s' % (g, f))

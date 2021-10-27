import os

for path, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            os.system('look.exe < data/%s' % (f, ))

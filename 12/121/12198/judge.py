import os

for pth, dirs, files in os.walk('ata/'):
    for f in files:
        g = f.replace('.in', '.out')
        os.system('lyx.exe < ata/%s > lyx.out && fc lyx.out data\\%s' % (f, g))

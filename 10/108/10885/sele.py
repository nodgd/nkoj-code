import os
import random

for pth,dirs,files in os.walk('data/'):
    tmp = files[40:]
    random.shuffle(tmp)
    files[40:] = tmp
    k = 0
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.ans')
            k += 1
            if k > 100: break
            os.system('cp data/%s data__/%s && cp data/%s data__/%s' % (f, f, g, g))

            
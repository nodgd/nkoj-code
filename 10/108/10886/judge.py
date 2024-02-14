import os
import random

for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.ans')
            os.system('cp data/%s input.txt && cp data/%s output.txt && spj_nkoj.exe > spj.out' % (f, g, ))
            sco = open('spj.out').read().replace('\n', '\\n')
            print(f, sco)
            if random.randint(1, 10) == 1:
                os.system('cp data/%s data__/%s && cp data/%s data__/%s' % (f, f, g, g))

            
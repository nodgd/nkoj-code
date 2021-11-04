import os

for path,dirs,files in os.walk('./'):
    for f in files:
        if f[-2:] != 'in': continue
        g = f[:-2] + 'out'
        h = f[:-2] + 'ans'
        print(f, end='    ', flush=True)
        os.system('cp data/%s input.txt && cp data/%s output.txt' % (f, g))
        os.system('spj_nkoj.exe')
        os.system('cp spj_nkoj.cpp data/%s' % (h, ))
        


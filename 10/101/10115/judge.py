import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            h = f.replace('.in', '.ans')
            res = open('data/' + g, 'r').readline().strip()
            if res == 'Yes':
                os.system('cp data/%s input.txt && cp data/%s output.txt' % (f, g))
                os.system('spj_nkoj.exe')
                os.system('mv data/%s data_yes/%s' % (f, f))
                os.system('mv data/%s data_yes/%s' % (g, g))
                os.system('cp spj_nkoj.cpp data_yes/%s' % (h, ))


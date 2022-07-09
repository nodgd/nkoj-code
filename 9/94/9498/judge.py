import os

for path,dirs,files in os.walk('data/'):
    for g in files:
        if g[-4:] == '.out':
            f = g.replace('.out', '.in')
            ans = open('data/' + g, 'r').readline().strip()
            if ans == '-1':
                os.system('mv data/%s da/%s && mv data/%s da/%s' % (f, f, g, g))
            else:
                os.system('cp data/%s input.txt && cp data/%s output.txt && spj_nkoj.exe' % (f, g))
                h = g.replace('.out', '.ans')
                os.system('cp spj_nkoj.cpp data/%s' % (h, ))
        

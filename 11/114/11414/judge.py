import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('cp data/%s input.txt' % (f, ))
            os.system('cp data/%s output.txt' % (g, ))
            os.system('spj_nkoj.exe > spj.out')
            out = open('output.txt').readline().strip()
            res = open('spj.out').read().replace('\n', '<br>')
            print(f, out, res)
            
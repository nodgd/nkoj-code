import os

for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            os.system('cp data/%s input.txt && cp data/%s output.txt && spj_nkoj.exe' % (f, f.replace('.in', '.out')))
import os

spj = open('spj_template.cpp').read()
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            res = open('data/' + f.replace('.in', '.out')).readlines()[1].strip()
            print(f, res)
            open('data/' + f.replace('.in', '.ans'), 'w').write(spj.replace('0x0', res))
            

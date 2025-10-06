import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            # g = f.replace('.in', '.ans')
            # os.system('cp data/%s input.txt && cp data/%s output.txt && spj_nkoj.exe' % (f, g, ))
            h = f.replace('.in', '.out')
            os.system('cp spj_nkoj.cpp data/%s' % (h, ))








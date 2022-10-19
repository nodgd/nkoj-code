import os

for d in ['data/', 'sample/']:
    for path,dirs,files in os.walk(d):
        for f in files:
            if f[-3:] == '.in':
                os.system('cp %s%s input.txt && my-1.exe < input.txt > output.txt' % (d, f, ))
                os.system('spj_lemon.exe input.txt output.txt output.txt 10 spj_sco.out spj_rep.out')
                r = open('spj_rep.out', 'r').readline().strip();
                print(f, r);
    
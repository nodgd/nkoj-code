import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            print(f)
            os.system('std.exe < data/%s > std.out' % (f, ));
            os.system('spj_lemon.exe data/%s std.out xxx 10 spj_sco.out spj_rep.out' % (f, ))
            

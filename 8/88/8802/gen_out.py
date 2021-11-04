import os

i = 0
for path,dirs,files in os.walk('in/'):
    for f in files:
        i += 1
        r = open('out/' + f).readline().strip()
        os.system('mv in/%s in/%s-%d.in' % (f, r, i))
        os.system('cp spj_nkoj.cpp in/%s-%d.out' % (r, i))

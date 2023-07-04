import os

os.system('g++ gen_all.cpp -o gen_all.exe -O2 && gen_all.exe')
os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=262144000')
# os.system('g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=262144000')
# os.system('g++ spj_lemon.cpp -o spj_lemon.exe -O2 -Wl,--stack=262144000')
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            a = os.system('std.exe < data/%s > std.out' % (f, ))
            b = os.system('spj_lemon.exe data/%s std.out xxx 10 spj_sco.out spj_rep.out' % (f, ))
            os.system('cp std.out data/%s' % (g, ))
            # os.system('my-1.exe < data/%s > my-1.out' % (f, ))
            # os.system('spj_lemon.exe data/%s my-1.out xxx 10 spj_sco.out spj_rep.out' % (f, ))
            # r = open('spj_rep.out').read()
            # print(f, r.replace('\n', ''))


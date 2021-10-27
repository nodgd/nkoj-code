import os

os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=262144000')
for path, dirs, files in os.walk('data0/in/'):
    for f in files:
        os.system('std.exe < data0/in/%s > data0/out/%s' % (f, f))
        res = open('data0/out/%s' % (f, ), 'r').readline().strip()
        print(f, res)
        if res == 'Yes':
            os.system('cp data0/in/%s data/y-%s' % (f, f.replace('.txt', '.in')))
            os.system('cp spj_nkoj.cpp data/y-%s' % (f.replace('.txt', '.out')))
        else:
            os.system('cp data0/in/%s data/n-%s' % (f, f.replace('.txt', '.in')))
            os.system('cp data0/out/%s data/n-%s' % (f, f.replace('.txt', '.out')))
    break


import os

os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            os.system('std.exe < data/%s > std.out && fc std.out data/%s' % (f, f.replace('.in', '.out')))
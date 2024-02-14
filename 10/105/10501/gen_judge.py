import os

os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
os.system('g++ std2.cpp -o std2.exe -O2 -Wl,--stack=524288000')

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('std.exe < data/%s > data/%s' % (f, g))
            os.system('std2.exe < data/%s > std2.out && fc std2.out data\\%s' % (f, g))

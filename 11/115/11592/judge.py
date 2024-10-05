import os

os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
os.system('g++ std2.cpp -o std2.exe -O2 -Wl,--stack=524288000')

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            print(f)
            os.system('std.exe < data/%s > std.out' % (f, ))
            os.system('std2.exe < data/%s > std2.out' % (f, ))
            os.system('fc std.out std2.out')

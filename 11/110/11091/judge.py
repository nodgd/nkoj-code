import os

name = 'wa2'
os.system('g++ %s.cpp -o %s.exe -O2 -Wl,--stack=524288000' % (name, name))
for path, dirs, files in os.walk('data/'):
    for fi in files:
        if fi[-3:] == '.in':
            fo = fi.replace('.in', '.out')
            os.system('%s.exe < data/%s > %s.out' % (name, fi, name))
            ans = open('data/%s' % (fo, ), 'r').read().strip()
            out = open('%s.out' % (name, ), 'r').read().strip()
            if ans != out:
                print('%s: ans=<%s> out=<%s>' % (fi, ans, out))
            else:
                print('%s: ok' % (fi, ))


import os

fi = 'data/data9-4.in'
fo = fi.replace('.in', '.out')

os.system('rm -f %s %s spj_sco.out spj_rep.out' % (fi, fo))
print('compiling')
os.system('g++ gen1.cpp -o gen1.exe -Wl,--stack=262144000 -O2 -Wall')
os.system('g++ my-1.cpp -o my-1.exe -Wl,--stack=262144000 -O2 -Wall')
os.system('g++ spj_lemon.cpp -o spj_lemon.exe -Wl,--stack=262144000 -O2 -Wall')

print('gen1.exe')
os.system('gen1.exe %s' % (fi, ))
print('my-1.exe')
os.system('my-1.exe < %s > %s' % (fi, fo))
print('spj_lemon.exe')
os.system('spj_lemon.exe %s %s xxx 10 spj_sco.out spj_rep.out' % (fi, fo))
with open('spj_rep.out', 'r') as f:
    print(f.readline().strip())

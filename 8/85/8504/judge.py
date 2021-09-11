import os

os.system('g++ gen.cpp -o gen.exe && gen.exe')
for j in range(1, 4):
    os.system('g++ fruit%d.cpp -o fruit%d.exe -O2' % (j, j, ))

for path, dirs, files in os.walk('data/'):
    for f in files:
        fi = path + f
        if fi[-2:] != 'in': continue
        fo = fi.replace('.in', '.ans')
        print(fi)
        for j in range(1, 4):
            os.system('fruit%d.exe < %s > fruit%d.ans' % (j, fi, j, ))
            os.system('cat fruit%d.ans' % (j, ))
        os.system('cp fruit2.ans ' + fo)

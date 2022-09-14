import os

dat = set()
for path, dirs, files in os.walk('data/'):
    for fn in files:
        f = open('data/' + fn, 'r')
        n = int(f.readline().strip())
        for i in range(n):
            t = f.readline().strip().split(' ')
            dat.add((int(t[0]), int(t[1])))
dat = sorted(list(dat))

f = open('all_data.txt', 'w')
f.write('int test_cases[][2] = {\n');
for t in dat:
    f.write('{%d,%d},\n' % (t[0], t[1]))
f.write('{%d,%d}\n' % (-1, -1))
f.write('};\n')
f.close()


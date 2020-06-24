import os

os.system('ls in/ > ls.log')
f = open('ls.log', 'r')
i = 1
j = 1
for fn in f:
    fn = fn.strip()
    if fn[:6] != 'sample':
        os.system('cp in/%s data%d.in' % (fn, i))
        os.system('cp out/%s data%d.out' % (fn, i))
        i += 1
    else:
        os.system('cp in/%s data-sample%d.in' % (fn, j))
        os.system('cp out/%s data-sample%d.out' % (fn, j))
        j += 1
f.close()
os.system('rm -f ls.log')

import os

spj = open('spj_nkoj.cpp', 'r').read()

for path,dirs,files in os.walk('data/'):
    for fn in files:
        if fn[-3:] == '.in':
            ans = ''
            f = open('data/' + fn.replace('.in', '.out'), 'r')
            k = 0
            for line in f:
                if line == 'YES\n' or line == 'NO\n':
                    ans += '"' + line.strip() + '",'
                    k += 1
            f.close()
            f = open('data/' + fn.replace('.in', '.ans'), 'w')
            f.write(spj.replace('////////', ans))
            f.close()
            print(fn, k)


import os

spj = open('spj_template.cpp', 'r').read()
for i in range(1, 29):
    Ans = ''
    fans = open('data/%03d.ans' % (i, ), 'r')
    while True:
        L = fans.readline()
        if len(L) == 0:
            break
        L = int(L.strip())
        if L == -1:
            Ans += '0'
        else:
            Ans += '1'
            for j in range(L):
                fans.readline()
    fans.close()
    print('i=%d, len(Ans)=%s' % (i, len(Ans), ))

    fout = open('data/%03d.out' % (i, ), 'w')
    fout.write('const char Ans[] = "%s";\n' % (Ans, ))
    fout.write(spj)
    fout.close()


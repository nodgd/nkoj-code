import os

def gen_spj():
    fs = open('spj_template.cpp', 'r')
    fs.readline()
    spj = fs.read()
    for i in range(1, 26):
        g = open('data/TestData%03d.out' % (i, ), 'r').readlines()
        d = 'int Answer[105] = { '
        for j in range(0, len(g), 2):
            try :
                x = int(g[j].strip())
                x = str(x) + ','
                d += x
            except:
                pass
        d += ' };'
        # print(d)

        fo = open('data/TestData%03d.ans' % (i, ), 'w')
        fo.write(d + '\n')
        fo.write(spj)
        fo.close()

gen_spj()


for i in range(1, 26):
    os.system('\
        cp data/TestData%03d.in input.txt && \
        cp data/TestData%03d.out output.txt && \
        cp data/TestData%03d.ans spj.cpp && \
        g++ spj.cpp -o spj.exe -O2 && \
        spj.exe ' % (i, i, i))

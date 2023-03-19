import os

for i in range(1, 88):
    os.system('cp data/TestData%03d.in input.txt && cp data/TestData%03d.out output.txt' % (i, i))
    os.system('spj_nkoj.exe > spj.out')
    res = open('spj.out', 'r').read().replace('\n', ' ')
    print(i, res)

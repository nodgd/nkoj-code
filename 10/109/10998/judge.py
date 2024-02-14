import os

for i in range(1, 41):
    res = open('data/a%d.out' % (i, )).readline().strip()
    if res == 'Yes':
        os.system('cp data/a%d.in input.txt' % (i, ))
        os.system('cp data/a%d.out output.txt' % (i, ))
        os.system('spj_nkoj.exe > spj.out')
        print(i, open('spj.out').read().replace('\n', '<br>'))
    else:
        print(i, 'No')
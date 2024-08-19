import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 11):
    os.system('cp data/circle%d.in input.txt' % (i, ))
    os.system('cp data/circle%d.ans output.txt' % (i, ))
    os.system('spj_nkoj.exe > spj.out')
    print(i, open('spj.out').read().replace('\n', '<br>'))

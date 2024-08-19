import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 16):
    os.system('cp data/data%d.in input.txt' % (i, ))
    os.system('cp data/data%d.out output.txt' % (i, ))
    os.system('cp spj_nkoj.cpp data/data%d.ans' % (i, ))
    os.system('spj_nkoj.exe')

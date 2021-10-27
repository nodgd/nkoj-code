import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 21):
    os.system('cp data/%d.in input.txt' % (i, ))
    os.system('cp data/%d.out output.txt' % (i, ))
    os.system('spj_nkoj.exe')
    os.system('cp spj_nkoj.cpp data/%d.ans' % (i, ))

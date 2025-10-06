import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 31):
    os.system('cp data/%d.in input.txt && cp data/%d.out output.txt && spj_nkoj.exe' % (i, i, ))






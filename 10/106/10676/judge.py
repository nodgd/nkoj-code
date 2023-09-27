import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 117):
    os.system('cp data/%03d.in input.txt && cp data/%03d.ans output.txt && spj_nkoj.exe' % (i, i))

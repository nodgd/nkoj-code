import os

for i in range(1, 29):
    os.system('cp data/%03d.in input.txt && cp data/%03d.ans output.txt && cp data/%03d.out spj.cpp && g++ spj.cpp -o spj.exe -O2 && spj.exe' % (i, i, i, ))

import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
for i in range(1, 4):
    os.system('cp data/%d.in input.txt && cp data/%d.out output.txt' % (i, i, ))
    os.system('my-5.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe')
    os.system('cp spj_nkoj.cpp data/%d.ans' % (i, ))

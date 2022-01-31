import os

for i in range(1, 15):
    os.system('cp %d.in input.txt' % (i, ))
    os.system('my-1.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe')
    os.system('cp spj_nkoj.cpp %d.out' % (i, ))

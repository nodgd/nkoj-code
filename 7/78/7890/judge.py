import os

for i in range(1, 11):
    os.system('cp data/data%d.in input.txt' % (i, ))
    os.system('cp data/data%d.in data_nk/data%d.in' % (i, i, ))
    os.system('cp spj_nkoj.c data_nk/data%d.out' % (i, ))
    os.system('my-1.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe')

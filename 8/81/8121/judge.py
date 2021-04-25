import os

for i in range(1, 51):
    print("case", i)
    os.system('cp data/data%d.in input.txt' % (i, ))
    os.system('my-1.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe')

os.system('rm input.txt output.txt')

import os

os.system('g++ my-1.cpp -o my-1.exe -O2')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 7):
    os.system('cp tree%d.in input.txt' % (i, ))
    os.system('my-1.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe')

import os

os.system('g++ std.cpp -o std.exe -O2')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 11):
    os.system('cp data/%d.in input.txt' % (i, ))
    os.system('std.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe')
    os.system('cp spj_nkoj.cpp data/%d.ans' % (i, ))
os.system('rm input.txt output.txt')

import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=262144000')
for i in range(1, 11):
    print('i=%d' % (i, ))
    os.system('cp data/TestData%03d.in input.txt' % (i, ))
    os.system('std.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe')


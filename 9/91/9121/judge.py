import os

for i in range(1, 21):
    os.system('cp data/%d.in input.txt' % (i, ))
    os.system('my-2.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe');
    os.system('cp spj_nkoj.cpp data/%d.out' % (i, ))

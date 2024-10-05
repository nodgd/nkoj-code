import os

os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 11):
    os.system('cp data/%d.in input.txt' % (i, ))
    os.system('std.exe < input.txt > output.txt')
    os.system('cp output.txt data/%d.ans' % (i, ))
    os.system('spj_nkoj.exe > spj.out')
    res = open('spj.out').read().replace('\n', '<br>')
    print(i, res)

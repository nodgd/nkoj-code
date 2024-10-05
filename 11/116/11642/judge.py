import os

for i in range(1, 11):
    os.system('cp data/%d.in input.txt' % (i, ))
    os.system('std.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe > spj.out')
    res = open('spj.out').read().replace('\n', '<br>')
    print(i, res)

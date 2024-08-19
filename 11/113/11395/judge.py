import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
for i in range(1, 21):
    os.system('cp data/%d.in input.txt' % (i, ))
    os.system('cp data/%d.out output.txt' % (i, ))
    os.system('spj_nkoj.exe > spj.out')
    res = open('spj.out').read().replace('\n', '<br>')
    print(i, res)
    if res[0] != '1': break
    os.system('cp spj_nkoj.cpp data/%d.ans' % (i, ))


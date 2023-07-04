import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
for i in range(1, 28):
    os.system('cp data/scc%d.in input.txt && cp data/scc%d.ans output.txt && spj_nkoj.exe > spj_nkoj.out' % (i, i))
    res = open('spj_nkoj.out').read().replace('\n', ' ')
    print(i, res)

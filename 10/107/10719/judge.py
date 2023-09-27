import os
import gen_spj

def gen_spj():
    ans = [
        -1,
        50,1000000,3,2000,1512,
        1001,11176,15120,10840,11432,
        52199,52199,52199,52199,52199,
        52199,201412,199162,75201473,95861937,
    ]
    spj = open('spj_template.cpp').read()
    for i in range(1, 21):
        open('data/%d.ans' % (i, ), 'w').write(spj.replace('0x0', str(ans[i])))


gen_spj()
for i in range(1, 21):
    os.system('cp data/%d.in input.txt && cp data/%d.out output.txt && cp data/%d.ans spj.cpp' % (i, i, i))
    os.system('g++ spj.cpp -o spj.exe -O2 && spj.exe > spj.out')
    print(i, open('spj.out').read().replace('\n', '\\n'))

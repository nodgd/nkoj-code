import os

os.system('g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000 -Wall')

for i in range(1, 77):
    os.system('cp data/TestData%03d.in input.txt' % (i, ))
    # os.system('cp data/TestData%03d.out output.txt' % (i, ))
    os.system('my-1.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe > spj.out')
    res = open('spj.out').read().replace('\n', '_')
    print('i=%d, res=%s' % (i, res))
    if res[0] != '1':
        break



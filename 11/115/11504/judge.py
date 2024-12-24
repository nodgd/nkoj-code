import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for i in range(1, 64):
    os.system(f'cp data/TestData%03d.in input.txt && cp data/TestData%03d.out output.txt && spj_nkoj.exe > spj.out' % (i, i, ))
    print(i, open('spj.out').read().replace('\n', '<br>'))

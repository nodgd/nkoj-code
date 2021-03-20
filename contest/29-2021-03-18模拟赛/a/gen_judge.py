import os

n = [
    1, 2, 3, 4, 7, 8, 9, 10,
    17, 18, 19, 20, 
    233, 344, 455, 566,
    997, 998, 999, 1000,
]

for i in range(len(n)):
    f = open('data/data%d.in' % (i, ), 'wb')
    f.write(bytes(str(n[i]) + '\n', encoding='utf8'))
    f.close()

os.system('g++ my-1.cpp -o my-1.exe')
os.system('g++ spj_lemon.cpp -o spj_lemon.exe')

for i in range(len(n)):
    os.system('my-1.exe < data/data%d.in > data/data%d.out' % (i, i ))
    os.system('spj_lemon.exe data/data%d.in data/data%d.out xxx 5 spj.out spj.log' % (i, i ))
    os.system('cp spj_nkoj.cpp data/data%d.ans' % (i, ))
    with open('spj.out', 'r') as f:
        print(n[i], f.readline().strip())

    

import os

os.system('g++ gen.cpp -o gen.exe -O2 && gen.exe')

for i in range(1, 21):
    print()
    os.system('my-1.exe < data/data%d.in > data/data%d.out' % (i, i ))
    f = open('data/data%d.out' % (i, ), 'r')
    K = f.readline().strip()
    print("data%d: K=%s" % (i, K))
    f.close()
    os.system('spj_lemon.exe data/data%d.in data/data%d.out xxx 5 CON CON' % (i, i ))

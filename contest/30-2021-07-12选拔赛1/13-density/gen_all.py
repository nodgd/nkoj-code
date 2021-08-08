import os

os.system('g++ gen.cpp -o gen.exe -O2')
os.system('g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=262144000')

for i in range(0, 11):
    os.system('gen.exe %d' % (i, ))
    os.system('my-1.exe < data/%d.in > data/%d.ans' % (i, i ))

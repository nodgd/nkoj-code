import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
os.system('g++ hyx.cpp -o hyx.exe -O2 -Wl,--stack=524288000')
for i in range(1, 11):
    os.system('cp data/data%d.in input.txt && cp data/data%d.out output.txt' % (i, i))
    os.system('hyx.exe < input.txt > output.txt && spj_nkoj.exe')

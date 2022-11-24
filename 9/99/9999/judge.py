import os

os.system('g++ gen_nkoj.cpp -o gen_nkoj.exe -O2')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
os.system('g++ my-1.cpp -o my-1.exe -O2')

for i in range(1, 11):
    os.system('gen_nkoj.exe && my-1.exe > output.txt && spj_nkoj.exe')
    os.system('cp gen_nkoj.cpp %d.in && cp spj_nkoj.cpp %d.out' % (i, i))


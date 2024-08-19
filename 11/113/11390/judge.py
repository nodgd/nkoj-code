import os

os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
os.system('g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000')
os.system('g++ gen_all.cpp -o gen_all.exe -O2 && gen_all.exe')
os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
for i in range(1, 11):
    os.system(f'cp data/{i}.in input.txt')
    os.system(f' my-1.exe < input.txt > output.txt')
    os.system(f'spj_nkoj.exe > spj.out')
    res = open('spj.out').read().replace('\n', '<br>')
    print(f"i={i}:", res)
    if res[0] != "1": break
    os.system(f'cp spj_nkoj.cpp data/{i}.ans')

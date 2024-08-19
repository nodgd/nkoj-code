import os

# name = 'offline-zkw'    # WA
# name = 'dsu-on-tree'    # TLE
# name = 'tree'           # WA
# name = 'gangster'       # WA
name = 'gjy'            # TLE

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
os.system(f'g++ {name}.cpp -o {name}.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for fi in files:
        if fi[-3:] == '.in':
            print(fi, end=' ', flush=True)
            fo = fi.replace('.in', '.out')
            ans = open('data/' + fo, 'r').readline().strip()
            if ans == 'NO': 
                print('skip')
                continue
            os.system(f'cp data/{fi} input.txt')
            os.system(f'{name}.exe < input.txt> output.txt')
            os.system('spj_nkoj.exe > spj_nkoj.out')
            rep = open('spj_nkoj.out').read()
            sco = rep.split('\n')[0]
            print(rep.replace('\n', '<br>'))
            # if sco != '1':
            #     break


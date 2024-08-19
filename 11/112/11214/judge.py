import os

name = 'std'

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
# os.system(f'g++ {name}.cpp -o {name}.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for fi in files:
        if fi[-3:] == '.in':
            fo = fi.replace('.in', '.out')
            Ans = open('data/' + fo, 'r').readline().split(' ')[0]
            print(f'{fi} Ans={Ans}', end=' ', flush=True)
            os.system(f'cp data/{fi} input.txt')
            os.system(f'cp data/{fo} output.txt')
            # os.system(f'{name}.exe < input.txt> output.txt')
            # ans = open('output.txt').readline().strip()
            # if Ans != ans:
            #     print(f' ans={ans} Wrong Answer', end=' ', flush=True)
            os.system('spj_nkoj.exe > spj_nkoj.out')
            rep = open('spj_nkoj.out').read()
            sco = rep.split('\n')[0]
            print(rep.replace('\n', '<br>'))
            print()


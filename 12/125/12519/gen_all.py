import os, datetime

LS = [
    ['data/sample.in'],
    [f'data/clique-{i}.in' for i in range(1, 6)],
    [f'data/max-depth2-{i}.in' for i in range(1, 6)],
    [f'data/tree-{i}.in' for i in range(1, 6)],
    [f'data/bipartite-{i}.in' for i in range(1, 6)],
    [f'data/ladder-{i}.in' for i in range(1, 6)],
    [f'data/general-{i}.in' for i in range(1, 6)],
]
spj_nkoj1 = open('spj_nkoj1.cpp', encoding='utf8').read()
gen_nkoj2 = open('gen_nkoj2.cpp', encoding='utf8').read()
spj_nkoj2 = open('spj_nkoj2.cpp', encoding='utf8').read()

for sid in range(7):
    print('sid=', sid)
    with open('ls.txt', 'w') as fls:
        for ls in LS[sid]:
            fls.write(ls + '\n')
    os.system('g++ gen_in1.cpp -o gen_in1.exe -O2 -Wl,--stack=524288000')
    os.system(f'gen_in1.exe > {sid}a.in')
    os.system(f'ls -l {sid}a.in')
    os.system(f'cp {sid}a.in input.txt')
    os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
    os.system('std.exe < input.txt > output.txt')
    open(f'{sid}a.out', 'w').write(spj_nkoj1)
    os.system('g++ spj_nkoj1.cpp -o spj_nkoj1.exe -O2 -Wl,--stack=524288000 -DLOCAL')
    t = datetime.datetime.now()
    os.system('spj_nkoj1.exe > spj.out')
    t = datetime.datetime.now() - t
    print('spj_nkoj1  clock=', t.microseconds)
    res = open('spj.out').read().replace('\n', '<br>')
    print(res)
    if res[0] != '1': break
    os.system('ls -l nodgd*.txt')
    os.system('g++ gen_nkoj2.cpp -o gen_nkoj2.exe -O2 -Wl,--stack=524288000 -DLOCAL')
    t = datetime.datetime.now()
    os.system(f'gen_nkoj2.exe > input.txt')
    t = datetime.datetime.now() - t
    print('gen_nkoj2  clock=', t.microseconds)
    os.system(f'ls -l input.txt')
    open(f'{sid}b.in', 'w', encoding='utf8').write(gen_nkoj2.replace('0x12519', f'0x12519{sid}'))
    os.system('std.exe < input.txt > output.txt')
    os.system('g++ spj_nkoj2.cpp -o spj_nkoj2.exe -O2 -Wl,--stack=524288000 -DLOCAL')
    t = datetime.datetime.now()
    os.system('spj_nkoj2.exe > spj.out')
    t = datetime.datetime.now() - t
    print('spj_nkoj2  clock=', t.microseconds)
    open(f'{sid}b.out', 'w', encoding='utf8').write(spj_nkoj2.replace('0x12519', f'0x12519{sid}'))
    res = open('spj.out').read().replace('\n', '<br>')
    print(res)
    if res[0] != '1': break



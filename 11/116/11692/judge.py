import os, shutil, time

# 生成数据
gen1 = open('nkoj/gen_encode.cpp').read()
spj1 = open('nkoj/spj_encode.cpp').read()
gen2 = open('nkoj/gen_decode.cpp').read()
spj2 = open('nkoj/spj_decode.cpp').read()
for x in range(10):
    pid = x * 2 + 1
    open(f'data/{pid}.in',  'w').write(gen1.replace('0x0;', str(x) + ';'))
    open(f'data/{pid}.out', 'w').write(spj1.replace('0x0;', str(x) + ';'))
    pid = x * 2 + 2
    open(f'data/{pid}.in',  'w').write(gen2.replace('0x0;', str(x) + ';'))
    open(f'data/{pid}.out', 'w').write(spj2.replace('0x0;', str(x) + ';'))

def compile_one(name):
    start_time = time.perf_counter()
    os.system(f'g++ {name}.cpp -o {name}.exe -O2 -Wl,--stack=524288000 -DDEBUG')
    end_time = time.perf_counter()
    print(f'      compile_one({name}) time={end_time - start_time}')

# 模拟运行
os.chdir('run/')
shutil.copy('../std.cpp', 'std.cpp')
compile_one('std')
for x in range(10):
    pid = x * 2 + 1
    shutil.copyfile(f'../data/{pid}.in', 'gen1.cpp')
    shutil.copyfile(f'../data/{pid}.out', 'spj1.cpp')
    compile_one('gen1')
    compile_one('spj1')
    os.system('gen1.exe > input.txt')
    os.system('std.exe < input.txt > output.txt')
    os.system('spj1.exe > spj1.out')
    shutil.copyfile('input.txt', 'input1.txt')
    shutil.copyfile('output.txt', 'output1.txt')
    res = open('spj1.out', 'r').read().replace('\n', '<br>')
    print(f'   spj1: {res}')
    # if res[0] != '1': break

    pid = x * 2 + 2
    shutil.copyfile(f'../data/{pid}.in', 'gen2.cpp')
    shutil.copyfile(f'../data/{pid}.out', 'spj2.cpp')
    compile_one('gen2')
    compile_one('spj2')
    os.system('gen2.exe > input.txt')
    os.system('std.exe < input.txt > output.txt')
    os.system('spj2.exe > spj2.out')
    shutil.copyfile('input.txt', 'input2.txt')
    shutil.copyfile('output.txt', 'output2.txt')
    res = open('spj2.out', 'r').read().replace('\n', '<br>')
    print(f'   spj2: {res}')
    if res[0] != '1': break
    print()


import os, shutil, time

def compile_one(name):
    start_time = time.perf_counter()
    os.system(f'g++ {name}.cpp -o {name}.exe -O2 -Wl,--stack=524288000 -DDEBUG')
    end_time = time.perf_counter()
    print(f'      compile_one({name}) time={end_time - start_time}')

# 生成数据
g1 = open('nkoj_template/gen_encode.cpp').read()
s1 = open('nkoj_template/spj_encode.cpp').read()
g2 = open('nkoj_template/gen_decode.cpp').read()
s2 = open('nkoj_template/spj_decode.cpp').read()
for i in range(0, 120):
    open(f'data/{i * 2}.in', 'w').write(g1.replace('0x0', str(i)))
    open(f'data/{i * 2}.out', 'w').write(s1)
    open(f'data/{i * 2 + 1}.in', 'w').write(g2)
    open(f'data/{i * 2 + 1}.out', 'w').write(s2.replace('0x0', str(i)))

# 模拟测试
compile_one('std')
shutil.move('std.exe', 'run/std.exe')
for i in range(0, 120):
    print(f'Case {i}:')
    shutil.copyfile(f'data/{i * 2}.in', 'run/gen1.cpp')
    shutil.copyfile(f'data/{i * 2}.out', 'run/spj1.cpp')
    shutil.copyfile(f'data/{i * 2 + 1}.in', 'run/gen2.cpp')
    shutil.copyfile(f'data/{i * 2 + 1}.out', 'run/spj2.cpp')

    os.chdir('run/')
    compile_one('gen1')
    compile_one('spj1')
    os.system('gen1.exe > input.txt')
    os.system('std.exe < input.txt > output.txt')
    shutil.copyfile('input.txt', 'input1.txt')
    shutil.copyfile('output.txt', 'output1.txt')
    os.system('spj1.exe > spj1.out')
    res = open('spj1.out', 'r').read().replace('\n', '<br>')
    print(f'   spj1: {res}')
    # if res[0] != '1': break

    compile_one('gen2')
    compile_one('spj2')
    os.system('gen2.exe > input.txt')
    os.system('std.exe < input.txt > output.txt')
    shutil.copyfile('input.txt', 'input2.txt')
    shutil.copyfile('output.txt', 'output2.txt')
    os.system('spj2.exe > spj2.out')
    res = open('spj2.out', 'r').read().replace('\n', '<br>')
    print(f'   spj2: {res}')
    # if res[0] != '1': break
    os.chdir('../')


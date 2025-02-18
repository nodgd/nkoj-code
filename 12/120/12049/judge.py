import os, shutil, time

def compile_one(name):
    start_time = time.perf_counter()
    os.system(f'g++ {name}.cpp -o {name}.exe -O2 -Wl,--stack=524288000 -DDEBUG')
    end_time = time.perf_counter()
    print(f'      compile_one({name}) time={end_time - start_time}')

# compile_one('std')
compile_one('gen_encode')
compile_one('spj_encode')
os.system('gen_encode.exe > input.txt')
os.system('std.exe < input.txt > output.txt')
os.system('spj_encode.exe > spj1.out')
shutil.copyfile('input.txt', 'input1.txt')
shutil.copyfile('output.txt', 'output1.txt')
res = open('spj1.out', 'r').read().replace('\n', '<br>')
print(f'   spj1: {res}')
# if res[0] != '1': break

compile_one('gen_decode')
compile_one('spj_decode')
os.system('gen_decode.exe > input.txt')
os.system('std.exe < input.txt > output.txt')
os.system('spj_decode.exe > spj2.out')
shutil.copyfile('input.txt', 'input2.txt')
shutil.copyfile('output.txt', 'output2.txt')
res = open('spj2.out', 'r').read().replace('\n', '<br>')
print(f'   spj2: {res}')
# if res[0] != '1': break


import os, shutil, time

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
os.system('g++ std2.cpp -o std2.exe -O2 -Wl,--stack=524288000')
for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.ans')
            shutil.copyfile('data/' + f, 'input.txt')
            # shutil.copyfile('data/' + g, 'output.txt')
            os.system('std2.exe < input.txt > output.txt')
            t = time.perf_counter()
            os.system('spj_nkoj.exe > spj.out')
            t = time.perf_counter() - t
            res = open('spj.out').read().replace('\n', '<br>')
            print(f, res, t)
            if res[0] != '1': break;
        
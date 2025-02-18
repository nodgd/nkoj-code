import os, shutil

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            shutil.copyfile('data/' + f, 'input.txt')
            # shutil.copyfile('data/' + g, 'output.txt')
            os.system('std.exe < input.txt > output.txt')
            os.system('spj_nkoj.exe > spj.out')
            print(f, open('spj.out').read().replace('\n', '<br>'))


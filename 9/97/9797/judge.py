import os

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            print(f, end=' ', flush=True)
            os.system('cp data/%s input.txt && cp data/%s output.txt && std.exe < input.txt > output.txt && spj_nkoj.exe' % (f, g))
            
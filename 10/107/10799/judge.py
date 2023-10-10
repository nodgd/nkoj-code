import os

name = 'std1'
os.system('g++ %s.cpp -o %s.exe -O2' % (name, name))
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            print(f, end=' ', flush=True)
            os.system('cp data/%s input.txt' % (f, ))
            os.system('%s.exe < input.txt > output.txt' % (name, ))
            # os.system('fc output.txt data\\%s' % (f.replace('.in', '.out'), ))


import os

os.system('g++ look.cpp -o look.exe -O2')

for path,dirs,files in os.walk('ball/'):
    for f in files:
        if f[-3:] == '.in':
            os.system('look.exe  ball/%s  look.out' % (f, ))
            res = open('look.out', 'r').readline().strip()
            print('f=%s  res=%s' % (f, res))

    
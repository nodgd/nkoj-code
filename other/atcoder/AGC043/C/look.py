import os

for path,dirs,files in os.walk('data_old/'):
    for fn in files:
        if fn[-3:] == '.in':
            f = open('data_old/' + fn, 'r')
            n = int(f.readline().strip())
            mm = []
            for i in range(3):
                m = int(f.readline().strip())
                mm.append(m)
                for j in range(m):
                    f.readline()
            print(fn, n, mm)

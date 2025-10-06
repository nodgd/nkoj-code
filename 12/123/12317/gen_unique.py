import os

data = {}
for pth, dirs, files in os.walk('data_old/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            di = open('data_old/' + f).read()
            if di in data.keys():
                os.system(f'rm data_old/{f} data_old/{g}')
            else:
                print(f)
                data[di] = f

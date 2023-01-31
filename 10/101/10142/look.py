import os

def look_all():
    for path,dirs,files in os.walk('data/'):
        for f in files:
            if f[-3:] == '.in':
                g = f.replace('.in', '.out')
                tmp = open('data/' + f, 'r').readline().strip().split(' ')
                n = int(tmp[0])
                k = int(tmp[1])
                print(f, n, k)
    
def copy_all():
    for path,dirs,files in os.walk('data/'):
        for f in files:
            try:
                i = int(f[3:5])
            except:
                i = int(f[3:4])
            print(f, i)
            if i == 9:
                i = 7
            elif i == 10:
                i = 8
            g = 'sub' + "%02d" % (i, ) + '-' + f
            os.system('cp data/%s data2/%s' % (f, g))
    

for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            os.system('std.exe < data/%s > std.out' % (f, ))
        


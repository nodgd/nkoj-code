import os

def look_all():
    for path,dirs,files in os.walk('data/'):
        for f in files:
            if f[-3:] == '.in':
                g = f.replace('.in', '.out')
                tmp = open('data/' + f, 'r').readline().strip()
                n = int(tmp)
                print(f, n)
    
def copy_all():
    s = [0, 1, 2, 2, 3, 3, 4, 4, 4, 4, 4]
    for path,dirs,files in os.walk('data/'):
        for f in files:
            try:
                i = int(f[3:5])
            except:
                i = int(f[3:4])
            print(f, i)
            g = 'sub' + "%02d" % (s[i], ) + '-' + f
            os.system('cp data/%s data2/%s' % (f, g))

def run_all():
    for path,dirs,files in os.walk('data/'):
        for f in files:
            if f[-3:] == '.in':
                os.system('std.exe < data/%s > std.out' % (f, ))
        

# look_all()
# copy_all()
run_all()

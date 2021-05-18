import os

def run():
    for i in range(1, 10):
        for j in range(1, 100):
            fn = "data/data%d-%02d" % (i, j)
            if os.path.exists(fn + '.in'):
                print(i, j)
                os.system('my-1.exe < %s.in > %s.out' % (fn, fn))

def check():
    for i in range(1, 10):
        for j in range(1, 100):
            fn = "data\\data%d-%02d" % (i, j)
            if os.path.exists(fn + '.in'):
                os.system('ztc.exe < %s.in > ztc.out' % (fn, ))
                os.system('fc %s.out ztc.out' % (fn, ))

# os.system('g++ gen.cpp -o gen.exe -O2 && gen.exe')
# run()
# check()
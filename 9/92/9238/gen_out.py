import os
from multiprocessing import Process

def proc_main(fn):
    os.system('my-2.exe < data/%s.in > data/%s.ans' % (fn, fn))
    print(fn)

if __name__ == '__main__':
    proc = []
    for path, dirs, files in os.walk('data/'):
        for f in files:
            if f[-3:] == '.in':
                p = Process(target=proc_main, args=(f[:-3], ))
                proc.append(p)
    for p in proc:
        p.start()
    for p in proc:
        p.join()
    

import os
from multiprocessing import Process

def run(i):
    os.system('my-1.exe < data/data%d.in > data/data%d.out' % (i, i))
    print('case %d finish' % (i, ))

if __name__ == '__main__':
    proc = []
    for i in range(1, 21):
        p = Process(target=run, args=(i, ))
        p.start()
    for p in proc:
        p.join()
    
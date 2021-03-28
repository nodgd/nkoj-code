import os
from multiprocessing import Process

def run(i):
    i = int(i)
    print('start', i)
    os.system('gen.exe %d' % (i, ))
    os.system('my-baoli.exe < data/data%d.in > data/data%d.out' % (i, i ))
    print('finish', i)

if __name__ == '__main__':
    proc = []
    for i in range(1, 5):
        p = Process(target=run, args=(i, ))
        p.start()
    for p in proc:
        p.join()



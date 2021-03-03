import os
from multiprocessing import Process

n = 59
p = 'wget -t 10 -q http://acm.student.cs.uwaterloo.ca/~acm00/210207/data/'

def download_one(k):
    k = int(k)
    os.system(p + 'B.%02d.dat -O data/data%02d.in' % (k, k))
    print('data%d.in' % (k, ))
    os.system(p + 'B.%02d.diff -O data/data%02d.out' % (k, k))
    print('data%d.out' % (k, ))

if __name__ == '__main__':
    proc = []
    for i in range(1, n + 1):
        pi = Process(target=download_one, args=(i, ))
        pi.start()
        proc.append(pi)
    for pi in proc:
        pi.join();
    os.system(p + 'B.cc -O std.cpp')

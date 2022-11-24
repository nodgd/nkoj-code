import os
import math

def gen_all():
    sid, pid = 1, 0
    n, q = 10, 20
    pid += 1
    os.system('python gen.py %d %d > data/%d-%02d.in' % (n, q, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, 4, sid, pid))
    pid += 1
    os.system('python gen_manysmall.py %d %d %d > data/%d-%02d.in' % (n, 3, 1, sid, pid))
    pid += 1
    os.system('python gen_periodic.py %d %d %d > data/%d-%02d.in' % (n, q, 4, sid, pid))
    pid += 1
    os.system('python gen_thuemorse.py %d %d %d > data/%d-%02d.in' % (n, q, 3, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, 6, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, 6, sid, pid))


    sid, pid = 2, 0
    n, q = 1000, 2000
    pid += 1
    os.system('python gen.py %d %d > data/%d-%02d.in' % (n, q, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))
    pid += 1
    os.system('python gen_manysmall.py %d %d %d > data/%d-%02d.in' % (n, math.ceil(math.sqrt(n)), 1, sid, pid))
    pid += 1
    os.system('python gen_periodic.py %d %d %d > data/%d-%02d.in' % (n, q, 10, sid, pid))
    pid += 1
    os.system('python gen_thuemorse.py %d %d %d > data/%d-%02d.in' % (n, q, 3, sid, pid))
    pid += 1
    os.system('python gen_thuemorse.py %d %d %d > data/%d-%02d.in' % (n, q, 7, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))

    n, q = 100000, 200000
    sid, pid = 3, 0
    pid += 1
    os.system('python gen.py %d %d > data/%d-%02d.in' % (n, q, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))
    pid += 1
    os.system('python gen_manysmall.py %d %d %d > data/%d-%02d.in' % (n, math.ceil(math.sqrt(n)), 1, sid, pid))
    pid += 1
    os.system('python gen_periodic.py %d %d %d > data/%d-%02d.in' % (n, q, 10, sid, pid))
    pid += 1
    os.system('python gen_thuemorse.py %d %d %d > data/%d-%02d.in' % (n, q, 3, sid, pid))
    pid += 1
    os.system('python gen_thuemorse.py %d %d %d > data/%d-%02d.in' % (n, q, 7, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))

    os.system('g++ my_gen_sort.cpp -o my_gen_sort.exe -O2')
    for p in range(1, pid + 1):
        os.system('my_gen_sort.exe data/%d-%02d.in' % (sid, p))


    sid, pid = 4, 0
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, 100, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, 100, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, 100, sid, pid))


    sid, pid = 5, 0
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q - 100, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q - 100, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q - 100, sid, pid))


    sid, pid = 6, 0
    pid += 1
    os.system('python gen.py %d %d > data/%d-%02d.in' % (n, q, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_bipartite.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))
    pid += 1
    os.system('python gen_manysmall.py %d %d %d > data/%d-%02d.in' % (n, math.ceil(math.sqrt(n)), 1, sid, pid))
    pid += 1
    os.system('python gen_periodic.py %d %d %d > data/%d-%02d.in' % (n, q, 10, sid, pid))
    pid += 1
    os.system('python gen_thuemorse.py %d %d %d > data/%d-%02d.in' % (n, q, 3, sid, pid))
    pid += 1
    os.system('python gen_thuemorse.py %d %d %d > data/%d-%02d.in' % (n, q, 7, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_twopointer.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q / 100, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q / 3, sid, pid))
    pid += 1
    os.system('python gen_worstcase.py %d %d %d > data/%d-%02d.in' % (n, q, q - q / 10, sid, pid))

# gen_all()

os.system('g++ my-1.cpp -o my-1.exe -O2')
for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('my-1.exe < data/%s > data/%s' % (f, g))

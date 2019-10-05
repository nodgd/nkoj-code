import os
import time

os.system('g++ my-2.cpp -o my-2.exe -Wl,--stack=256000000')
for i in range(1, 11):
    print('run.py i = %d' % (i, ))
    os.system('gen.exe %d' % (i, ))
    st_time = time.time()
    os.system('my-2.exe < data/garbage%d.in > data/garbage%d.ans' % (i, i))
    en_time = time.time()
    print('time = ', en_time - st_time)
for i in range(1, 4):
    print('run.py sample i = %d' % (i, ))
    st_time = time.time()
    os.system('my-2.exe < data/garbage-sample%d.in > data/garbage-sample%d.ans' % (i, i))
    en_time = time.time()
    print('time = ', en_time - st_time)
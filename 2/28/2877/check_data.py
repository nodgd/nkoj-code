import os
import numpy as np

for case in range(1, 11):
    file_name = 'data/TestData%03d.in' % (case, )
    print('case = ', case)
    max_sum_b = 0
    with open(file_name) as f:
        T = int(f.readline().strip())
        print('    T = ', T)
        while T > 0:
            T -= 1
            N = int(f.readline())
            a = np.asarray([int(x) for x in f.readline().strip().split(' ')])
            b = np.asarray([int(x) for x in f.readline().strip().split(' ')])
            c = np.asarray([int(x) for x in f.readline().strip().split(' ')])
            print('    N = ', N)
            print('    a: ', np.min(a), np.max(a))
            print('    b: ', np.min(b), np.max(b), np.sum(b))
            max_sum_b = max(max_sum_b , np.sum(b))
            print('    c: ', np.min(c), np.max(c))
            if np.max(a) != N or np.min(a) != 1:
                print('    bad array: a')
            if np.max(c) != N or np.min(c) != 1:
                print('    bad array: c')
print('max_sum_b = ', max_sum_b)

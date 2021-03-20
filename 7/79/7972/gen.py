import os

for i in range(1, 11):
    for j in range(1, 11):
        fn = 'data/data%d_%d' % (i, j)
        if os.path.exists(fn + '.in'):
            os.system('cp spj_nkoj.cpp ' + fn + '.out')
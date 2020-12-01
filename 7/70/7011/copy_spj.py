import os

for i in range(1, 21):
    for j in range(1, 21):
        fn = 'data/data%d-%d.out' % (i, j)
        if os.path.exists(fn):
            os.system('cp spj_nkoj.cpp ' + fn)

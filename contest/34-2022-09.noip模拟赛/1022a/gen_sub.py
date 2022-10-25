import os

l = [1, 5, 9, 13, 17, 41]

for i in range(len(l) - 1):
    for j in range(l[i], l[i + 1]):
        os.system('mv data/tsmm%d.in data/%d-%02d.in' % (j, i + 1, j))
        os.system('mv data/tsmm%d.out data/%d-%02d.ans' % (j, i + 1, j))

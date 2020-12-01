import os
from random import randint

d = [[], [], [], [], [], [], [], [], []]

# n = 1
d[0].append([1, 1, 1])

# n = 2
d[1].append([2, 1, 1])
d[1].append([2, 1, 2])
d[1].append([2, 2, 1])
d[1].append([2, 2, 2]) # n small -1

# n <= 10
d[2].append([3, 2, 3]) # n small -1
d[2].append([4, 2, 3])
d[2].append([5, 2, 3])
d[2].append([6, 2, 3])
d[2].append([7, 2, 3]) 
d[2].append([10, 5, 2])
d[2].append([10, 2, 5])
d[2].append([10, 10, 1])
d[2].append([10, 1, 10])
d[2].append([10, 3, 4])
d[2].append([10, 7, 2])
d[2].append([10, 4, 4]) # n big -1

# n <= 20
d[3].append([20, 3, 7])
d[3].append([19, 3, 7])
d[3].append([19, 4, 5])
d[3].append([19, 5, 4])
d[3].append([14, 3, 6])
d[3].append([17, 3, 6])
d[3].append([18, 3, 6])
d[3].append([19, 3, 6]) # n big -1
d[3].append([19, 13, 4])
d[3].append([19, 10, 10])
d[3].append([18, 10, 10]) # n small -1
d[3].append([20, 5, 12])

# n <= 200
d[4].append([123, 45, 67])
d[4].append([123, 45, 78])
d[4].append([123, 56, 78]) # n small -1
d[4].append([123, 12, 11])
d[4].append([133, 12, 11]) # n big -1
d[4].append([123, 3, 41])
d[4].append([126, 21, 6])
d[4].append([101, 10, 10]) # n big -1
d[4].append([101, 50, 50])
d[4].append([101, 51, 51]) # n small -1
d[4].append([200, 25, 8])
d[4].append([200, 13, 16])
d[4].append([200, 13, 1])
d[4].append([200, 13, 55])
d[4].append([200, 13, 100])
d[4].append([200, 13, 162])
d[4].append([200, 13, 188])
d[4].append([200, 13, 189]) # n small -1
d[4].append([200, 102, 99]) # n small -1
d[4].append([200, 101, 99])
d[4].append([200, 105, 96])
d[4].append([200, 106, 1]) # n big -1

# n <= 3000
for i in range(-2, 2 + 1):
    d[5].append([3000, 100, 30 + i]) # n big -1
    d[5].append([3000, 1619, 1381 + i]) # n small -1
    d[5].append([3000, 47, 64 + i]) # n big -1
    d[5].append([3000, 73, randint(1, 3000)])

# n <= 300000   min(a,b)=1
for i in range(3):
    n = randint(200000, 300000)
    d[6].append([n, n - i, 1]) # n big -1
    d[6].append([n, 1, n - i])

# n <= 300000   a+b>n
for i in range(3):
    n = randint(200000, 300000)
    a = randint(1, n)
    d[7].append([n, a, n - a + i])
    d[7].append([n, n - a + i, a]) # n big -1

# n <= 300000
for i in range(2):
    n = randint(200000, 300000)
    a = randint(1, n)
    for j in range(3):
        d[8].append([n, a, (n - 1) // a + j])
        d[8].append([n, (n - 1) // a + j, a])
    for j in range(3):
        d[8].append([n, a, n - a + j])
        d[8].append([n, n - a + j, a])
    for j in range(3):
        d[8].append([n, randint(1, n), randint(1, n)])
d[8].append([300000, 300000, 1])
d[8].append([300000, 1, 300000])
d[8].append([300000, 300000, 300000])
d[8].append([300000, 1, 1])
d[8].append([300000, 147, 2040])
d[8].append([300000, 147, 2041])
d[8].append([300000, 881, 340])
d[8].append([300000, 881, 341])
d[8].append([300000, 65537, 32769])
d[8].append([300000, 65555, 32777])
d[8].append([300000, 142857, 148395])
d[8].append([300000, 12, 55])

n = [len(di) for di in d]
print(n, sum(n))

for i in range(len(d)):
    for j in range(len(d[i])):
        with open('data/data%d-%d.in' % (i + 1, j + 1), 'wb') as f:
            text = '%d %d %d\n' % tuple(d[i][j])
            f.write(bytes(text, encoding='utf8'))


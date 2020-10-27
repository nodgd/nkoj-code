import os

n = [
    3, 4, 5, 6, 7, 8, 9, 10,
    11, 12, 13, 14, 15, 16, 17, 18, 
    19, 20, 195, 196, 197, 198, 199, 200,
    1000, 1001, 1002, 1003, 1004, 1005, 1269, 1926,
    2333, 3444, 3995, 3996, 3997, 3997, 3999, 4000,
]

print('len(n) =', len(n))
for i in range(len(n)):
    os.system('cp spj.cpp data/data%d.out' % (i, ))
    f = open('data/data%d.in' % (i, ), 'w')
    f.write(str(n[i]) + '\n')
    f.close()

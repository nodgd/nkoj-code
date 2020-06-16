import os

x = [ -1,
    1, 12, 14, 15, 16, 17,
    18, 19, 20, 2, 3, 4, 5,
    6, 7, 8, 9, 10, 11, 13
]

def look():
    for i in range(1, 21):
        f = open('data/TestData%03d.in' % (i, ), 'r')
        a = f.readline().strip()
        print('i=%d, Case,N=%s' % (i, a))
def rename():
    for i in range(1, 21):
        os.system('cp data/TestData%03d.in data/data%d.in' % (x[i], i))
        os.system('cp data/TestData%03d.out data/data%d.out' % (x[i], i))
def relook():
    for i in range(1, 21):
        f = open('data/data%d.in' % (i, ), 'r')
        a = f.readline().strip()
        print('i=%d, Case,N=%s' % (i, a))

look()
rename()
relook()

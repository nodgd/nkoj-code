import os

n = 26
p = 'wget http://acm.student.cs.uwaterloo.ca/~acm00/201024/data/'

os.system(p + 'C.cc -O std.cpp')
for i in range(1, n + 1):
    os.system(p + 'C.%02d.dat -O data/data%02d.in' % (i, i))
    os.system(p + 'C.%02d.diff -O data/data%02d.out' % (i, i))

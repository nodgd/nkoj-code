import os

for i in range(1, 98):
    os.system('cp data_ori/graph.i%02d data/data%02d.in' % (i, i ))
    os.system('cp spj_nkoj.cpp data/data%02d.out' % (i, ))

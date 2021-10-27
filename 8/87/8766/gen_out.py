import os

spj = open('spj_nkoj.cpp', 'r').readlines()

for path, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] != "out": continue
        line = open("data/" + f).readline().strip().split(' ')
        K = int(line[0])
        L = int(line[1])
        fout = open("data/" + f.replace('.out', '.ans'), "w")
        fout.write("int ansK = %d, ansL = %d;\n" % (K, L))
        fout.writelines(spj)
        fout.close()

import os

for i in range(0, 10):
    os.system('cp data/maze%d.in input.txt' % (i, ))
    os.system('std.exe < input.txt > output.txt')
    os.system('cp data/maze%d.ans spj.cpp' % (i, ))
    os.system('g++ spj.cpp -o spj.exe')
    os.system('spj.exe')


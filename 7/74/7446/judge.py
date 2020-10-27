import os
for i in range(1, 5):
    n = [0, 15, 1, 21, 12][i]
    for j in range(1, n + 1):
        os.system('cp popcount/data%d-%d.in input.txt' % (i, j))
        os.system('my-1.exe < input.txt > output.txt') 
        print('data%d-%d: ' % (i, j), end='', flush=True)
        os.system('spj.exe 2> spj.log')

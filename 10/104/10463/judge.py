import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
# os.system('g++ william.cpp -o william.exe -O2')
for i in range(1, 21):
    # print('Case %d: ' % (i, ), end='', flush=True)
    os.system('cp data/grandmaster%d.in input.txt' % (i, ))
    os.system('cp data/grandmaster%d.ans output.txt' % (i, ))
    # os.system('william.exe < input.txt > output.txt')
    os.system('spj_nkoj.exe')


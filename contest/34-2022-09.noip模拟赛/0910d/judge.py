import os

def judge_testdata():
    for i in range(1, 21):
        os.system('my-1.exe < data/%d.in > data/%d.ans' % (i, i ))
        os.system('deaf2.exe < data/%d.in > deaf2.out && fc data\\%d.ans deaf2.out' % (i, i))

def judge_sample():
    for i in range(1, 7):
        os.system('my-1.exe < sample/candy%d.in > sample/candy%d.ans' % (i, i ))
        os.system('deaf2.exe < sample/candy%d.in > deaf2.out && fc sample\\candy%d.ans deaf2.out' % (i, i))

# judge_sample()
judge_testdata()
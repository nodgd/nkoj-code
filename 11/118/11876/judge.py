import os

for i in range(1, 21):
    os.system('cp data/%d.in input.txt && cp data/%d.out output.txt && spj_nkoj.exe' % (i, i))

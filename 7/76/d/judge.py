import os

def judge():
    for i in range(1, 6):
        for j in range(1, 20):
            fin = 'data/data%d-%d.in' % (i, j)
            if os.path.exists(fin):
                print(fin)
                os.system('std < ' + fin + ' > std.out')
                os.system('spj_lemon.exe ' + fin + ' std.out xxx 10 spj_sco.out spj_rep.out')
                if os.system('fc spj_sco.out sco.out'):
                    return

with open('sco.out', 'w') as f:
    f.write('10\n')
judge()
os.system('rm sco.out')

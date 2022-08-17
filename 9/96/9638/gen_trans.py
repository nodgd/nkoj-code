import os

for path,dirs,files in os.walk('data_ori/'):
    for f in files:
        h = 1 if f[-3:] == '.in' else 2
        os.system('gen_trans_one.exe ' + f + ' ' + str(h))

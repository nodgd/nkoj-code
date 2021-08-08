import os

for path, dirs, files in os.walk('data/'):
    for fn in files:
        if fn[-2:] == 'in':
            os.system('cp spj_nkoj.cpp data/' + fn.replace('in', 'ans'))

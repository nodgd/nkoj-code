import os

for path, dirs, files in os.walk('./'):
    for d in dirs:
        if d[:4] == 'Task':
            for path2, dirs2, files2 in os.walk(d):
                for f in files2:
                    if f[-3:] == '.in':
                        os.system('cp %s/%s data/%s-%s' % (d, f, d, f))
                        os.system('cp spj_nkoj.cpp data/%s-%s' % (d, f.replace('.in', '.out')))
                break
    break


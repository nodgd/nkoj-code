import os

name_list = ['lz', 'rqoi', 'bf']
name_list = ['lz', 'hyx', 'rqoi']
for name in name_list:
    if not os.path.exists('%s.exe' % (name, )):
        os.system('g++ %s.cpp -o %s.exe -O2 -Wl,--stack=524288000' % (name, name))

for pth, dirs, files in os.walk('data/'):
    for fi in files:
        if fi[-3:] != '.in':
            continue
        print(fi)
        for name in name_list:
            os.system('%s.exe < data/%s > %s.out' % (name, fi, name))
        for name in name_list:
            if name != name_list[0]:
                os.system('fc %s.out %s.out' % (name_list[0], name))
        os.system('cp lz.out data/%s' % (fi.replace('.in', '.out'), ))
    


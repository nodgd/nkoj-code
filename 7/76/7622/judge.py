import os

if not os.system('g++ spj_lemon.cpp -o spj_lemon.exe'):
    for i in range(1, 10):
        for j in range(1, 100):
            fn = "data/data%d-%d.in" % (i, j)
            if os.path.exists(fn):
                os.system('my-1.exe < ' + fn + ' > my-1.out')
                os.system('spj_lemon.exe ' + fn + ' my-1.out xxx 10 spj_sco.out spj_rep.out')
                # os.system('cp spj_nkoj.cpp ' + fn[:-2] + "ans")
                with open('spj_sco.out', 'r') as f:
                    print(fn, f.readline().strip())

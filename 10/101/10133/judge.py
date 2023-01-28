import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2')
for path,dirs,files in os.walk('pod_tests/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            print(f, g)
            if open('pod_tests/' + g, 'r').readline().strip() == 'TAK':
                os.system('cp pod_tests/%s input.txt && cp pod_tests/%s output.txt && spj_nkoj.exe' % (f, g))
        
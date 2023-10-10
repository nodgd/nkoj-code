import os

def gen_all():
    os.system("g++ gen_one.cpp -o gen_one.exe -O2 -Wl,--stack=524288000")
    # test data
    os.system("gen_one.exe data/1 997 1000 ---")
    os.system("gen_one.exe data/2 10000 9998 ---")
    os.system("gen_one.exe data/3 199999 200000 S=S")
    os.system("gen_one.exe data/4 200000 199996 inc")
    os.system("gen_one.exe data/5 200000 200000 ---")
    # sample
    os.system("gen_one.exe data/vegetable3 10000 10000 ---")
    os.system("gen_one.exe data/vegetable4 200000 200000 S=S")
    os.system("gen_one.exe data/vegetable5 200000 200000 inc")


gen_all()
os.system('g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000')
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            res = os.system('std.exe < data/%s > std.out && fc std.out data\\%s' % (f, g, ))
            if res: break


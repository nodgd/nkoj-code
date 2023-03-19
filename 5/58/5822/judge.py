import os

os.system('g++ gen_all.cpp -o gen_all.exe -O2')
os.system('g++ sthing.cpp -o sthing.exe -O2')
os.system('g++ william.cpp -o william.exe -O2')

def duipai():
    os.system('g++ gen_one.cpp -o gen_one.exe -O2')
    ok = 1
    while ok:
        os.system('gen_one.exe')
        for i in range(1, 101):
            if not os.path.exists('data/%d.in' % (i, )):
                break
            os.system('william.exe < data/%d.in > william.out && sthing.exe < data/%d.in > sthing.out' % (i, i, ))
            w = open('william.out').read().strip()
            s = open('sthing.out').read().strip()
            if w != s:
                print('%d.in: w=%s s=%s\n' % (i, w, s))
                ok = 0
        if ok:
            print('ok=%d' % (ok, ))
            ok += 1

duipai()

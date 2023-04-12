import os

os.system('g++ my-wa.cpp -o my-wa.exe -O2 -Wl,--stack=262144000')
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('my-wa.exe < data/%s > my-wa.out' % (f, ))
            ans = open('data/%s' % (g, )).read().strip()
            out = open('my-wa.out').read().strip()
            print(f, 'out =', out, 'ans =', ans)
            if ans != out:
                print('wrong answer!')
                break


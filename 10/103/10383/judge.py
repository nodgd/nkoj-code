import os

os.system('g++ my-2.cpp -o my-2.exe -O2 -Wl,--stack=262144000')
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('my-2.exe < data/%s > my-2.out' % (f, ))
            ans = open('data/%s' % (g, )).read().strip()
            out = open('my-2.out').read().strip()
            print(f, 'out =', out, 'ans =', ans)
            if ans != out:
                print('wrong answer!')
                break


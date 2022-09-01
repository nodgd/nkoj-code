import os, sys

spj = open('spj_template.cpp', 'r').read()

def main():
    for path, dirs, files in os.walk('data/'):
        for f in files:
            if f[-4:] == '.out':
                ans = open('data/' + f, 'r').readline().strip()
                g = f.replace('.out', '.ans')
                open('data/' + g, 'w').write(spj.replace('0x0', ans))
    return
    for path, dirs, files in os.walk('data/'):
        for f in files:
            if f[-3:] == '.in':
                f = 'data/' + f
                g = f.replace('.in', '.out')
                h = f.replace('.in', '.ans')
                os.system('cp %s input.txt && cp %s output.txt && cp %s spj.cpp' % (f, g, h))
                os.system('g++ spj.cpp -o spj.exe -O2 && spj.exe > spj.out')
                res = open('spj.out', 'r').readline().strip()
                print(f, res)
                if res != '1 ok':
                    break
                os.system('rm input.txt output.txt spj.cpp')

main()

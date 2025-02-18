import os


for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.ans')
            ans = open(f'data/{g}').read().strip()
            if ans == 'NO':
                print(f, ans)
            else:
                os.system(f'cp data/{f} input.txt && cp data/{g} output.txt && spj_nkoj.exe > spj.out')
                # os.system('std.exe < input.txt > output.txt')
                res = open('spj.out').read().replace('\n', '<br>')
                print(f, res)
                if res[0] != '1': break

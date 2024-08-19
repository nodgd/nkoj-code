import os

name_list = [
    'std1',
    'std2',
    'std3',
    # 'std4',
    'std5',
]
ans = []
for name in name_list:
    print(name)
    if not os.path.exists(name + '.out'):
        os.system(f'g++ {name}.cpp -o {name}.exe -O2 -Wl,--stack=524288000')
        os.system(f'{name}.exe < data/1.in > {name}.out')
    out = [float(line.strip()) for line in open(f'{name}.out')]
    ans.append(out)

Ans = []
for i in range(len(ans[0])):
    a = []
    s = 0.0
    for j in range(len(ans)):
        a.append(ans[j][i])
        s += ans[j][i]
    # if max(a) - min(a) > 15:
    #     print('i=%d, min=%.2f, max=%.2f, a=' % (i, min(a), max(a)), a)
    s /= len(a)
    if max(a) - s > 8 or s - min(a) > 3:
        print('i=%d, min=%.2f, max=%.2f, a=' % (i, min(a), max(a)), a)
    Ans.append(s)

f = open('data/1.out', 'w')
for x in Ans:
    f.write('%.10lf\n' % (x, ))
f.close()


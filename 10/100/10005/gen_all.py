import os

pre = '<h4>input:</h4><pre>'
suf = '</pre>'

text = open('uoj.html', 'r', encoding='utf8').read()
sid = 0
pid = 0
l = text.find(pre)
while l != -1:
    l += len(pre)
    text = text[l:]
    r = text.find(suf)
    data = text[:r - 1]
    if pid == 0 or pid == 20 or pid == 40 or pid == 60:
        sid += 1
    pid += 1
    print(sid, pid, 'data=', data)
    open('data/%d-%02d.in' % (sid, pid), 'w').write(data)
    r += len(suf)
    text = text[r:]
    l = text.find(pre)

os.system('g++ std.cpp -o std.exe -O2')
for path,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            g = f.replace('.in', '.out')
            os.system('std.exe < data/%s > data/%s' % (f, g))

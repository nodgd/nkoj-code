import os, re

in_pre = '<div class="name">Input</div>[^<]*<div class="text"><pre>'
in_suf = '</pre></div>'
in_reg = in_pre + r'[^<?]+' + in_suf
ans_pre = '<div class="name">Jury\'s answer</div>[^<]*<div class="text"><pre>'
ans_suf = '</pre></div>'
ans_reg = ans_pre + r'[^<?]+' + ans_suf

doc = open("cf.html", "r", encoding="utf-8").read()
data_in = re.compile(in_reg).findall(doc)
data_ans = re.compile(ans_reg).findall(doc)

os.system('rm -rf data*')
os.system('mkdir data')
fi = open('data/data.all.in', 'w')
fo = open('data/data.all.out', 'w')
for k in range(len(data_in)):
    i = data_in[k][len(in_pre):-len(in_suf)]
    a = data_ans[k][len(ans_pre):-len(ans_suf)]
    if i[-3:] == '...' or a[-3:] == '...': continue
    if i[-1] != '\n': i = i + '\n'
    if a[-1] != '\n': a = a + '\n'
    open('data/data%d.in' % (k, ), 'w').write(i)
    open('data/data%d.ans' % (k, ), 'w').write(a)
    fi.write(i)
    fo.write(a)
fi.close()
fo.close()

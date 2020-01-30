import os
import re

f = open("cf.html", "r", encoding="utf-8")
doc = f.read()
f.close()

pattern_in = re.compile(r'<div class="text"><pre class="input">[^<?]+</pre></div>') 
data_in = pattern_in.findall(doc)
pattern_ans = re.compile(r'<div class="text"><pre class="answer">[^<?]+</pre></div>') 
data_ans = pattern_ans.findall(doc)


os.system('rm -rf data*')
os.system('mkdir data')
fi = open('data/data.all.in', 'w')
fo = open('data/data.all.out', 'w')
for k in range(1, len(data_in)):
    i = data_in[k][37:-12]
    a = data_ans[k][38:-12]
    # print("in = ", data_in[k])
    # print("ans = ", data_ans[k])
    # print("i = ", i)
    # print("a = ", a)
    if len(re.findall('\.\.\.', i)):
        continue
    if i[-1] != '\n':
        i = i + '\n'
    if a[-1] != '\n':
        a = a + '\n'
    f = open('data/data%d.in' % (k, ), 'w')
    f.write(i)
    f.close()
    f = open('data/data%d.ans' % (k, ), 'w')
    f.write(a)
    f.close()

    fi.write(i)
    fo.write(a)

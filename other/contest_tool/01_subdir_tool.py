# coding: utf-8
# 复制到lemon的source目录下运行
import os, shutil

for path,dirs,files in os.walk('./'):
    p = path[2:].replace('\\', '/')
    if p == '':
        continue
    l = len(p.split('/'))
    if l == 1:
        # 选手目录下的cpp，建立与cpp同名的文件夹，然后把cpp复制进去。遇到非cpp则删除文件。
        for f in files:
            if f[-4:] == '.cpp':
                d = p + '/' + f[:-4]
                src = p + '/' + f
                dst = d + '/' + f
                if not os.path.exists(d):
                    os.mkdir(d)
                if not os.path.exists(dst):
                    shutil.copyfile(src, dst)
            else:
                os.remove(p + '/' + f)
        # 选手目录/某目录，找到与同名的cpp文件并复制到选手目录下。若无同名cpp则删除这个文件夹。
        for d in dirs:
            src = p + '/' + d + '/' + d + '.cpp'
            dst = p + '/' + d + '.cpp'
            if os.path.isfile(src):
                if not os.path.exists(dst):
                    shutil.copyfile(src, dst)
            else:
                shutil.rmtree(p + '/' + d)
    elif l == 2:
        # 选手目录/某目录，将无关的文件和文件夹全部删除。
        g = p.split('/')[-1] + '.cpp'
        for f in files:
            if f != g:
                os.remove(p + '/' + f)
        for d in dirs:
            shutil.rmtree(p + '/' + d)

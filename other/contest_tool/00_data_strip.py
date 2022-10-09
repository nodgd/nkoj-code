# coding: utf-8
# 复制到lemon的data目录下使用
import os
from multiprocessing import Process, Lock

def trans_one(pth, fn, lock):
    # 一个单独进程，将一个文件正规化（行末空格、文末换行、\r\n转\n）
    lines = open(pth + '/' + fn, 'r').readlines()
    lock.acquire()
    print(pth + '/' + fn, '::', len(lines), 'lines')
    lock.release()
    f = open(pth + '/' + fn, 'wb')
    for line in lines:
        while len(line) > 0 and (line[-1] == ' ' or line[-1] == '\r' or line[-1] == '\n'):
            line = line[:-1]
        line += '\n'
        f.write(line.encode('utf-8'))
    f.close()

if __name__ == '__main__':
    proc = []
    lock = Lock()
    for pth, dirs, files in os.walk('./'):
        p = pth[2:].replace('\\', '/')
        if p == '':
            continue
        for fn in files:
            if fn[-3:] == '.in' or fn[-4:] == '.out'  or fn[-4:] == '.ans':
                p = Process(target=trans_one, args=(pth, fn, lock))
                p.start()
                proc.append(p)
    for p in proc:
        p.join()

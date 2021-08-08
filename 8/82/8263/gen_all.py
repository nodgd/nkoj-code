import os

def gen_one(name):
    fi = open('data.old/' + name + '.in', 'r')
    fo = open('data/' + name + '.in', 'w')
    for line in fi.readlines()[1:]:
        fo.write(line)
    fi.close()
    fo.close()

    fi = open('data.old/' + name + '.out', 'r')
    fo = open('data/' + name + '.out', 'w')
    for line in fi.readlines()[2:]:
        fo.write(line)
    fi.close()
    fo.close()

if __name__ == '__main__':
    fm = open('mapping', 'r')
    vis = []
    for line in fm:
        name = line.strip().split(' ')[1]
        if name in vis:
            continue
        vis.append(name)
        gen_one(name)


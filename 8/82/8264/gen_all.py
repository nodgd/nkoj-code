import os

def gen_one(name, full_name):
    fi = open('data.old/' + name + '.in', 'r')
    fo = open('data/' + full_name + '.in', 'w')
    for line in fi.readlines()[1:]:
        fo.write(line)
    fi.close()
    fo.close()

    fi = open('data.old/' + name + '.out', 'r')
    fo = open('data/' + full_name + '.out', 'w')
    for line in fi.readlines()[2:]:
        fo.write(line)
    fi.close()
    fo.close()

if __name__ == '__main__':
    fm = open('mapping', 'r')
    vis = []
    gr = {}
    id = {}
    for line in fm:
        group = line.strip().split(' ')[0]
        name = line.strip().split(' ')[1]
        if name in vis:
            continue
        vis.append(name)
        if group not in id.keys():
            id[group] = len(id)
        if group not in gr.keys():
            gr[group] = 0
        gr[group] += 1
        gen_one(name, '%d-%s-%02d-%s' % (id[group], group, gr[group], name))


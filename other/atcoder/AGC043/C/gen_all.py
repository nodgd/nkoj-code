import os

def gen_copy(fn, pid):
    fn = 'data_old/' + fn + '.in'
    gn = 'data/' + str(pid) + '.in'
    os.system('cp %s %s' % (fn, gn))
    fn = fn.replace('.in', '.out')
    gn = gn.replace('.in', '.out')
    os.system('cp %s %s' % (fn, gn))

def gen_sub3(fn, pid):
    fn = 'data_old/' + fn + '.in'
    gn = 'data/' + str(pid) + '.in'
    f = open(fn, 'r')
    N = int(f.readline().strip())
    M = int(f.readline().strip())
    E = []
    for j in range(M):
        E.append(f.readline())
    f.close()
    f = open(gn, 'w')
    f.write(str(N) + '\n')
    for i in range(3):
        f.write(str(M) + '\n')
        for j in range(M):
            f.write(E[j])
    f.close()
    os.system('std.exe < data/%d.in > data/%d.out' % (pid, pid))

if __name__ == '__main__':
    gen_copy('quite_small_08', 1)
    gen_copy('quite_small_09', 2)
    gen_copy('small_clique_09', 3)
    gen_copy('small_random_09', 4)
    
    gen_copy('small_clique_01', 5)
    gen_copy('small_clique_00', 6)
    gen_copy('small_clique_06', 7)
    gen_copy('small_random_04', 8)
    gen_copy('small_random_00', 9)
    gen_copy('small_random_06', 10)

    gen_sub3('clique_01', 11)
    gen_sub3('random_01', 12)
    gen_sub3('max_clique_00', 13)
    gen_sub3('max_random_00', 14)

    gen_copy('clique_01', 15)
    gen_copy('random_01', 16)
    gen_copy('max_clique_01', 17)
    gen_copy('max_clique_02', 18)
    gen_copy('max_random_01', 19)
    gen_copy('max_random_02', 20)
    

import os, datetime

name = 'my-1'
os.system("g++ gen.cpp -o gen.exe")
os.system("g++ %s.cpp -o %s.exe -O2" % (name, name, ))
os.system("g++ spj_lemon.cpp -o spj_lemon.exe -O2")

def gen_one():
    mm = 1e9
    for i in range(10000):
        os.system('gen.exe')
        os.system("%s.exe < datax.in > %s.out" % (name, name, ))
        m = int(open('%s.out' % (name, ), 'r').readline().strip())
        if m > 0 and m < mm:
            mm = m
            print('i=%d, m=%d' % (i, m, ))
            os.system('cp datax.in datax2.in')
    
def run():
    os.system('gen.exe')
    t = datetime.datetime.now()
    os.system("%s.exe < datax.in > %s.out" % (name, name, ))
    t = datetime.datetime.now() - t
    print("%s.exe:\t%dms" % (name, t.seconds, ))
    os.system("spj_lemon.exe datax.in %s.out xxx 10 spj_sco.out spj_rep.out" % (name, ))
    print("spj_lemon.exe:\t" + open('spj_rep.out').readline().strip())

if __name__ == "__main__":
    run()

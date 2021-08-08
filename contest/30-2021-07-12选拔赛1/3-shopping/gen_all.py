import os


os.system('g++ gen_cf.cpp -o gen_cf.exe -O2')
os.system('g++ validator.cpp -o validator.exe -O2')
os.system('rm -rf data/*')

t = 0
def gen_one(subtask, n, seed):
    global t
    t += 1
    print('gen_cf %d %d %d > $' % (subtask, n, seed))
    os.system('gen_cf.exe %d %d %d > data/%d-%d.in' % (subtask, n, seed, subtask, t))
    os.system('validator.exe < data/%d-%d.in --group subtask%d' % (subtask, t, subtask))


gen_one(1, 1, 11)
gen_one(1, 100, 11)
gen_one(1, 500000, 11)
gen_one(1, 500000, 21)
gen_one(1, 500000, 31)

gen_one(2, 1, 11)
gen_one(2, 11, 11)
gen_one(2, 11, 21)
gen_one(2, 11, 22)
gen_one(2, 11, 23)
gen_one(2, 11, 31)
gen_one(2, 11, 41)

gen_one(3, 1, 11)
gen_one(3, 100, 11)
gen_one(3, 100, 21)
gen_one(3, 100, 31)
gen_one(3, 100, 41)
gen_one(3, 100, 42)
gen_one(3, 100, 51)
gen_one(3, 100, 53)

gen_one(4, 1, 11)
gen_one(4, 100, 11)
gen_one(4, 100, 21)
gen_one(4, 100, 31)
gen_one(4, 100, 41)

gen_one(5, 100, 11)
gen_one(5, 100, 21)
gen_one(5, 100, 22)
gen_one(5, 100, 23)
gen_one(5, 100, 31)
gen_one(5, 100, 41)

gen_one(6, 100, 11)
gen_one(6, 100, 21)
gen_one(6, 100, 22)
gen_one(6, 100, 23)
gen_one(6, 100, 31)
gen_one(6, 100, 41)

gen_one(7, 500000, 11)
gen_one(7, 500000, 21)
gen_one(7, 500000, 31)
gen_one(7, 500000, 41)
gen_one(7, 500000, 51)
gen_one(7, 500000, 61)
gen_one(7, 500000, 71)
gen_one(7, 500000, 72)
gen_one(7, 500000, 73)
gen_one(7, 500000, 81)
gen_one(7, 500000, 91)
gen_one(7, 500000, 92)
gen_one(7, 500000, 93)

gen_one(8, 1, 11)
gen_one(8, 500000, 11)
gen_one(8, 500000, 21)
gen_one(8, 500000, 22)
gen_one(8, 500000, 23)
gen_one(8, 500000, 31)
gen_one(8, 500000, 32)
gen_one(8, 500000, 33)
gen_one(8, 500000, 41)
gen_one(8, 500000, 51)

gen_one(9, 2, 11)
gen_one(9, 500000, 11)
gen_one(9, 500000, 12)
gen_one(9, 500000, 13)
gen_one(9, 500000, 21)
gen_one(9, 500000, 22)
gen_one(9, 500000, 23)

gen_one(10, 500000, 11)
gen_one(10, 500000, 21)
gen_one(10, 500000, 31)
gen_one(10, 500000, 41)
gen_one(10, 500000, 51)
gen_one(10, 500000, 61)
gen_one(10, 500000, 71)
gen_one(10, 500000, 72)
gen_one(10, 500000, 73)
gen_one(10, 500000, 81)
gen_one(10, 500000, 91)
gen_one(10, 500000, 92)
gen_one(10, 500000, 93)



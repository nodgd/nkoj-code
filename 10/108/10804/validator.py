import os

os.system('g++ validator.cpp -o validator.exe -O2 -Wl,--stack=524288000')
for i in range(1, 53):
    print("i=%d" % (i, ))
    os.system('validator.exe < data/%d.in' % (i, ))

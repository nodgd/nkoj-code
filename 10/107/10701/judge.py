import os

os.system('g++ spj_nkoj.cpp -o spj_nkoj.exe -O2 -Wl,--stack=524288000')
for pth,dirs,files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            print(f)
            # os.system('cp data/%s input.txt && std < input.txt > output.txt && spj_nkoj.exe' % (f, ))
            os.system('cp data/%s input.txt && std < input.txt > output.txt && spj_nkoj.exe > spj.out' % (f, ))
            if open('spj.out').readline().strip() != '1':
                break

import os

for pth, dirs, files in os.walk('data/'):
    for f in files:
        if f[-3:] == '.in':
            fin = open('data/' + f)
            line = fin.readline()
            if line.strip() != 'tXwyMZV19lL68RlQwHgOG0E5XaXD61x1':
                fin.close()
            else:
                data = fin.read()
                fin.close()
                open('data/' + f, 'w').write(data)

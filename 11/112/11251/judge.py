import os

for i in range(1, 4):
    os.system(f'cp data/{i}.in input.txt && cp data/{i}.out output.txt && spj_nkoj.exe')

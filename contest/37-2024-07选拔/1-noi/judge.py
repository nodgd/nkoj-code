import os

os.system('g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000')
os.system('g++ noi_whjhr.cpp -o noi_whjhr.exe -O2 -Wl,--stack=524288000')
for i in range(1, 6):
    os.system(f'my-1.exe < data_test/{i}.in > my-1.out')
    os.system(f'noi_whjhr.exe < data_test/{i}.in > noi_whjhr.out')
    os.system('fc my-1.out noi_whjhr.out')

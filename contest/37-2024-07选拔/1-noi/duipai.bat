@echo off
g++ gen_one.cpp -o gen_one.exe -O2
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000
g++ my-baoli.cpp -o my-baoli.exe -O2 -Wl,--stack=524288000
:loop
gen_one.exe > datax.in
my-1.exe < datax.in > my-1.out
my-baoli.exe < datax.in > my-baoli.out
fc my-1.out my-baoli.out
if not errorlevel 1 goto loop


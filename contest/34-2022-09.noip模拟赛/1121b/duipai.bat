@echo off
g++ gen_one.cpp -o gen_one.exe -O2
g++ my-2.cpp -o my-2.exe -O2
g++ my-baoli.cpp -o my-baoli.exe -O2
:loop
gen_one.exe > datax.in
my-2.exe < datax.in > my-2.out
my-baoli.exe < datax.in > my-baoli.out
fc my-2.out my-baoli.out
if not errorlevel 1 goto loop


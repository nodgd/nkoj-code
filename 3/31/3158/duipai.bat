@echo off
g++ gen_one.cpp -o gen_one.exe -O2 
g++ my-1.cpp -o my-1.exe -O2
g++ my-3.cpp -o my-3.exe -O2
:loop
gen_one.exe > datax.in
my-1.exe < datax.in > my-1.out
my-3.exe < datax.in > my-3.out
fc my-1.out my-3.out
if not errorlevel 1 goto loop




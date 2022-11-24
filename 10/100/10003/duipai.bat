@echo off
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=262144000
g++ my-2.cpp -o my-2.exe -O2 -Wl,--stack=262144000
g++ gen.cpp -o gen.exe -O2 
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
my-2.exe < datax.in > my-2.out
fc my-1.out my-2.out
if not errorlevel 1 goto loop

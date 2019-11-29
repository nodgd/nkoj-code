@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe -O2
g++ my-2.cpp -o my-2.exe -O2
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
my-2.exe < datax.in > my-2.out 2> my-2.log
fc my-1.out my-2.out
if not errorlevel 1 goto loop

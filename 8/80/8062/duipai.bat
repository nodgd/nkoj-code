@echo off
g++ gen2.cpp -o gen2.exe
g++ my-1.cpp -o my-1.exe -O2
g++ my-2.cpp -o my-2.exe
:loop
gen2.exe
my-1.exe < datax.in > my-1.out
my-2.exe < datax.in > my-2.out 2> my-2.log
fc my-1.out my-2.log
if not errorlevel 1 goto loop
my-2.exe < datax.in > my-2.out 2>&1

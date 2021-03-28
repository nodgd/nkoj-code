@echo off
g++ gen2.cpp -o gen2.exe
g++ my-3.cpp -o my-3.exe -O2
g++ my-2.cpp -o my-2.exe -O2
:loop
gen2.exe
my-3.exe < datax.in > my-3.out 2>my-3.log
my-2.exe < datax.in > my-2.out
fc my-3.out my-2.out
if not errorlevel 1 goto loop
my-3.exe < datax.in > my-3.out 2>&1

@echo off
g++ gen.cpp -o gen.exe
g++ my-2.cpp -o my-2.exe -O2
g++ my-3.cpp -o my-3.exe -O2
:loop
gen.exe
my-2.exe < datax.in > my-2.out
my-3.exe < datax.in > my-3.out
fc my-2.out my-3.out
if not errorlevel 1 goto loop
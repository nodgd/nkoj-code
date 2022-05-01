@echo off
g++ my-3.cpp -o my-3.exe -O2
g++ my-2.cpp -o my-2.exe -O2
g++ gen.cpp -o gen.exe -O2
:loop
gen.exe
my-3.exe < datax.in > my-3.out
my-2.exe < datax.in > my-2.out
fc my-3.out my-2.out
if not errorlevel 1 goto loop

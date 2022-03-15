@echo off
g++ gen2.cpp -o gen2.exe -O2
g++ my-1.cpp -o my-1.exe -O2
g++ my-baoli.cpp -o my-baoli.out -O2
:loop
gen2.exe
my-1.exe < datax.in > my-1.out
my-baoli.exe < datax.in > my-baoli.out
fc my-1.out my-baoli.out
if not errorlevel 1 goto loop

@echo off
g++ gen.cpp -o gen.exe -O2
g++ my-3.cpp -o my-3.exe -O2
g++ my-baoli.cpp -o my-baoli.exe -O2
:loop
gen.exe
my-3.exe < datax.in > my-3.out
my-baoli.exe < datax.in > my-baoli.out
fc my-3.out my-baoli.out
if not errorlevel 1 goto loop


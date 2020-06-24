@echo off
g++ gen.cpp -o gen.exe
g++ my-4.cpp -o my-4.exe
g++ my-2.cpp -o my-2.exe
:loop
gen.exe
my-4.exe < datax.in > my-4.out
my-2.exe < datax.in > my-2.out
fc my-4.out my-2.out
if not errorlevel 1 goto loop


@echo off
g++ my-2.cpp -o my-2.exe
g++ my-4.cpp -o my-4.exe
g++ gen.cpp -o gen.exe
:loop
gen.exe
my-2.exe < datax.in > my-2.out
my-4.exe < datax.in > my-4.out
fc my-2.out my-4.out
if not errorlevel 1 goto loop

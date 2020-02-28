@echo off
g++ my-1.cpp -o my-1.exe
g++ my-2.cpp -o my-2.exe
g++ gen.cpp -o gen.exe
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
my-2.exe < datax.in > my-2.out
fc my-1.out my-2.out
if not errorlevel 1 goto loop

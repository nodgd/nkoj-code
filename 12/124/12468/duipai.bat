@echo off
g++ my-3.cpp -o my-3.exe -O2 
g++ my-4.cpp -o my-4.exe -O2 
g++ gen.cpp -o gen.exe -O2
:loop
gen.exe > 1.in
my-3.exe < 1.in > my-3.out
my-4.exe < 1.in > my-4.out
fc my-3.out my-4.out
if not errorlevel 1 goto loop


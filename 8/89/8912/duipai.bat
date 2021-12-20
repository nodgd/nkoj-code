@echo off
g++ my-wa.cpp -o my-wa.exe -O2
g++ my-2.cpp -o my-2.exe -O2 
g++ gen.cpp -o gen.exe -O2
:loop
gen.exe
my-wa.exe < datax.in > my-wa.out
my-2.exe < datax.in > my-2.out
fc my-wa.out my-2.out
if not errorlevel 1 goto loop

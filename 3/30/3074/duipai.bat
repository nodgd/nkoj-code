@echo off
g++ gen.cpp -o gen.exe -O2 
g++ my-1.cpp -o my-1.exe -O2
g++ my-old.cpp -o my-old.exe -O2
:loop
gen.exe
my-1.exe < datax.in > my-1.out
my-old.exe < datax.in > my-old.out
fc my-1.out my-old.out
if not errorlevel 1 goto loop

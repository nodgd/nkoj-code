@echo off
g++ gen_small.cpp -o gen_small.exe
g++ my-old.cpp -o my-old.exe
g++ my-1.cpp -o my-1.exe
:loop
gen_small.exe
my-old.exe < datax.in > my-old.out
my-1.exe < datax.in > my-1.out
fc my-1.out my-old.out
if not errorlevel 1 goto loop


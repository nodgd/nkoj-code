@echo off
g++ gen.cpp -o gen.exe
:loop
gen.exe
my-2.exe < datax.in > my-2.out
sky.exe < datax.in > sky.out
fc my-2.out sky.out
if not errorlevel 1 goto loop

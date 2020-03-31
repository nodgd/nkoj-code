@echo off
g++ gen.cpp -o gen.exe
:loop
gen.exe
my-7.exe < datax.in > my-7.out
my-3.exe < datax.in > my-3.out
fc my-7.out my-3.out
if not errorlevel 1 goto loop

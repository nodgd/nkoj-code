@echo off
g++ gen.cpp -o gen.exe
gcc spj.c -o spj.exe
g++ my-1.cpp -o my-1.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
spj.exe < datax.in > spj.out
fc spj.out spj1.out
if not errorlevel 1 goto loop

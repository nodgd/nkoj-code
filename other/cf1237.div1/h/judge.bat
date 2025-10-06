@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe
g++ spj.cpp -o spj.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
spj.exe > spj.out
fc spj.out spj.ans
if not errorlevel 1 goto loop

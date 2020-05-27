@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe
g++ mas.cpp -o max.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
mas.exe < datax.in > mas.out
fc my-1.out mas.out
if not errorlevel 1 goto loop

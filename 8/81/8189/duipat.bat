@echo off
g++ gen.cpp -o gen.exe
g++ my-2.cpp -o my-2.exe -O2
g++ deaf.cpp -o deaf.exe -O2
:loop
gen.exe
my-2.exe < datax.in > my-2.out
deaf.exe < datax.in > deaf.out
fc my-2.out deaf.out
if not errorlevel 1 goto loop


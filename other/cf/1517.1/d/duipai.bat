@echo off
g++ gen.cpp -o gen.exe -O2
g++ my-1.cpp -o my-1.exe -O2
g++ jly.cpp -o jly.exe -O2
:loop
gen.exe
my-1.exe < datax.in > my-1.out
jly.exe < datax.in > jly.out
fc my-1.out jly.out
if not errorlevel 1 goto loop

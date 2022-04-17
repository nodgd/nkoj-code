@echo off
g++ gen1.cpp -o gen1.exe -O2
g++ std0.cpp -o std0.exe -O2
g++ my-2.cpp -o my-2.exe -O2
:loop
gen1.exe
std0.exe < datax.in > std0.out
my-2.exe < datax.in > my-2.out
fc std0.out my-2.out
if not errorlevel 1 goto loop

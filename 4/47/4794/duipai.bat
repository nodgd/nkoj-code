@echo off
g++ gen.cpp -o gen.exe -O2
g++ my-3.cpp -o my-3.exe -Wl,--stack=262144000 -O2
g++ my-1.cpp -o my-1.exe -Wl,--stack=262144000 -O2
:loop
gen.exe
my-1.exe < datax.in > my-1.out
my-3.exe < datax.in > my-3.out
fc my-1.out my-3.out
if not errorlevel 1 goto loop

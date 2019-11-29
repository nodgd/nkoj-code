@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe
g++ phd.cpp -o phd.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
phd.exe < datax.in > phd.out
fc my-1.out phd.out
if not errorlevel 1 goto loop


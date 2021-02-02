@echo off
g++ gen.cpp -o gen.exe
g++ my-2.cpp -o my-2.exe -Wl,--stack=262144000 -Wall -O2
g++ ztc2.cpp -o ztc2.exe -Wl,--stack=262144000 -Wall -O2
:loop
gen.exe
my-2.exe < datax.in > my-2.out
ztc2.exe < datax.in > ztc2.out
fc my-2.out ztc2.out
if not errorlevel 1 goto loop

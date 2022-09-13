@echo off
g++ gen_one.cpp -o gen_one.exe -O2 -Wl,--stack=262144000
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=262144000
g++ deaf.cpp -o deaf.exe -O2 -Wl,--stack=262144000
:loop
gen_one.exe > datax.in
my-1.exe < datax.in > my-1.out
deaf.exe < datax.in > deaf.out
fc my-1.out deaf.out
if not errorlevel 1 goto loop

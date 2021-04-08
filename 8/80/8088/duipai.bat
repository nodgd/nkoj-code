@echo off
g++ gen2.cpp -o gen2.exe -O2
g++ my-1.cpp -o my-1.exe
g++ spj2.cpp -o spj2.exe -O2 -Wl,--stack=262144000
:loop
gen2.exe
my-1.exe < datax.in > my-1.out
spj.exe datax.in my-1.out xxx 10 spj.out spj.log
spj2.exe datax.in my-1.out xxx 10 spj2.out spj2.log
fc spj2.out spj.out
if not errorlevel 1 goto loop


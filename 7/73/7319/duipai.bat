@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe
g++ karin.cpp -o karin.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
karin.exe < datax.in > karin.out
fc my-1.out karin.out
if not errorlevel 1 goto loop

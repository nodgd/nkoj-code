@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe
g++ my-2.cpp -o my-2.exe
:loop
gen.exe 9
my-1.exe < data/data9.in > my-1.out
my-2.exe < data/data9.in > my-2.out
fc my-1.out my-2.out
if not errorlevel 1 goto loop

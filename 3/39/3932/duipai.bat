@echo off
g++ gen.cpp -o gen.exe
:loop
gen.exe
ob.exe < datax.in > ob.out
my-1.exe < datax.in > my-1.out
fc my-1.ans ob.out
if not errorlevel 1 goto loop

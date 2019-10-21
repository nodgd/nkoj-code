@echo off
g++ gen.cpp -o gen.exe
g++ my-baoli.cpp -o my-baoli.exe
g++ my-2.cpp -o my-2.exe
:loop
gen.exe
my-baoli.exe < datax.in > my-baoli.out
my-2.exe < datax.in > my-2.out
fc my-2.out my-baoli.out
if not errorlevel 1 goto loop

@echo off
g++ gen.cpp -o gen.exe
g++ grh.cpp -o grh.exe
g++ my-1.cpp -o my-1.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
grh.exe < datax.in > grh.out
fc my-1.out grh.out
if not errorlevel 1 goto loop

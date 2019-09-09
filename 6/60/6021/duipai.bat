@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe
g++ winer.cpp -o winer.exe
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
winer.exe < datax.in > winer.out
fc my-1.out winer.out
if not errorlevel 1 goto loop
pause

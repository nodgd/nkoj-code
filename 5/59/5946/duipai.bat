@echo off
g++ my-1.cpp -o my-1.exe 
g++ xuan.cpp -o xuan.exe
g++ gen.cpp -o gen.exe
:loop
gen.exe > datax4.in
my-1.exe < datax4.in > my-1.out
xuan.exe < datax4.in > xuan.out
fc my-1.out xuan.out
if not errorlevel 1 goto loop
pause

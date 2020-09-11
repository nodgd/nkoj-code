@echo off
g++ gen.cpp -o gen.exe
g++ grh.cpp -o grh.exe
g++ ztc.cpp -o ztc.exe
:loop
gen.exe
grh.exe < datax.in > grh.out
ztc.exe < datax.in > ztc.out
fc grh.out ztc.out
if not errorlevel 1 goto loop

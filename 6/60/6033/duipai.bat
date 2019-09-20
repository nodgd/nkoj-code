@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe
g++ pd.cpp -o pd.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
pd.exe < datax.in > pd.out
fc my-1.out pd.out
if not errorlevel 1 goto loop

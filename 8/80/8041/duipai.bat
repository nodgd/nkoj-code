@echo off
g++ gen3.cpp -o gen3.exe
g++ my-1.cpp -o my-1.exe -O2
g++ grhombus.cpp -o grhombus.exe -O2
:loop
gen3.exe 1
my-1.exe < datax.in > my-1.out
grhombus.exe < datax.in > grhombus.out
fc my-1.out grhombus.out
if not errorlevel 1 goto loop

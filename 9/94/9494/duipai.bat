@echo off
g++ gen.cpp -o gen.exe -O2
g++ wa.cpp -o wa.exe -O2
g++ ac.cpp -o ac.exe -O2
:loop
gen.exe > datax.in
ac.exe < datax.in > ac.out
wa.exe < datax.in > wa.out
fc ac.out wa.out
if not errorlevel 1 goto loop

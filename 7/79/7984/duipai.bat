@echo off
g++ gen_one.cpp -o gen_one.exe -O2
g++ std.cpp -o std.exe -O2
g++ wa.cpp -o wa.exe -O2
:loop
gen_one.exe > datax.in
std.exe < datax.in > std.out
wa.exe < datax.in > wa.out
fc std.out wa.out
if not errorlevel 1 goto loop




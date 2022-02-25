@echo off
g++ gen.cpp -o gen.exe -O2
g++ std.cpp -o std.exe -O2 
g++ my-1.cpp -o my-1.exe -O2
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
std.exe < datax.in > std.out
fc std.out my-1.out
if not errorlevel 1 goto loop

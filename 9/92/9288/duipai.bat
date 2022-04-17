@echo off
g++ gen2.cpp -o gen2.exe -O2
g++ std.cpp -o std.exe -O2
g++ william.cpp -o william.exe -O2 
:loop
gen2.exe
william.exe < datax.in > william.out
std.exe < datax.in > std.out
fc william.out std.out
if not errorlevel 1 goto loop

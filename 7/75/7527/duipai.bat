@echo off
g++ my-1.cpp -o my-1.exe
g++ std.cpp -o std.exe
g++ gen2.cpp -o gen2.exe
:loop
gen2.exe
my-1.exe < datax.in > my-1.out
std.exe < datax.in > std.out
fc my-1.out std.out
if not errorlevel 1 goto loop


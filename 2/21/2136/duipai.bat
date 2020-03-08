@echo off
g++ gen.cpp -o gen.exe
g++ std.cpp -o std.exe
g++ my-1.cpp -o my-1.exe
:loop
gen.exe
std.exe < datax.in > std.out
my-1.exe < datax.in > my-1.out
fc my-1.out std.out
if not errorlevel 1 goto loop


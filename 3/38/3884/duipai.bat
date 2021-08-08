@echo off
g++ my-1.cpp -o my-1.exe
g++ gen.cpp -o gen.exe
g++ std.cpp -o std.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
std.exe < datax.in > std.out
fc my-1.out std.out
if not errorlevel 1 goto loop


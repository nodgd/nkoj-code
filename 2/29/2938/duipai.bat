@echo off
g++ gen.cpp -o gen.exe
g++ std.cpp -o std.exe
g++ my-3.cpp -o my-3.exe
:loop
gen.exe
std.exe < datax.in > std.out
my-3.exe < datax.in > my-3.out
fc my-3.out std.out
if not errorlevel 1 goto loop

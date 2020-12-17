@echo off
g++ gen2.cpp -o gen2.exe
g++ std.cpp -o std.exe -Wl,--stack=262144000
g++ my-1.cpp -o my-1.exe -Wl,--stack=262144000
:loop
gen2.exe
std.exe < datax.in > std.out
my-1.exe < datax.in > my-1.out
fc my-1.out std.out
if not errorlevel 1 goto loop

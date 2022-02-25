@echo off
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=262144000
g++ std.cpp -o std.exe -O2 -Wl,--stack=262144000
g++ gen.cpp -o gen.exe -O2
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
std.exe < datax.in > std.out
fc my-1.out std.out
if not errorlevel 1 goto loop

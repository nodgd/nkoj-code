@echo off
g++ gen.cpp -o gen.exe -O2
g++ my-2.cpp -o my-2.exe -O2 -Wl,--stack=262144000
g++ std.cpp -o std.exe -O2 -Wl,--stack=262144000
:loop
gen.exe
my-2.exe < datax.in > my-2.out
std.exe < datax.in > std.out
fc my-2.out std.out
if not errorlevel 1 goto loop

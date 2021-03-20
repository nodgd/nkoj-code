@echo off
g++ gen.cpp -o gen.exe -O2
g++ my-1.cpp -o my-1.exe -Wl,--stack=25600000
g++ std.cpp -o std.exe -Wl,--stack=25600000
:loop
gen.exe
my-1.exe < datax.in > my-1.out
std.exe < datax.in > std.out
fc my-1.out std.out
if not errorlevel 1 goto loop

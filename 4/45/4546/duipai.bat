@echo off
g++ gen_one.cpp -o gen_one.exe -O2
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000
g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000
:loop
gen_one.exe > datax.in
my-1.exe < datax.in > my-1.out
std.exe < datax.in > std.out
fc my-1.out std.out
if not errorlevel 1 goto loop

@echo off
g++ gen_one.cpp -o gen_one.exe -O2 -Wl,--stack=524288000
g++ wa.cpp -o wa.exe -O2 -Wl,--stack=524288000
g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000
:loop
gen_one.exe > 1.in
std.exe < 1.in > std.out
wa.exe < 1.in > wa.out
fc std.out wa.out
if not errorlevel 1 goto loop

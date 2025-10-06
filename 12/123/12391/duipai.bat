@echo off
g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000
g++ ljr.cpp -o ljr.exe -O2 -Wl,--stack=524288000
g++ gen_one.cpp -o gen_one.exe -O2 -Wl,--stack=524288000
:loop
gen_one.exe > 1.in
std.exe < 1.in > std.out
ljr.exe < 1.in > ljr.out
fc std.out ljr.out
if not errorlevel 1 goto loop


